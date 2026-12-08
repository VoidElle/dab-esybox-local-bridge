# Esybox local BLE protocol

These notes come from observing the H2D app's local-connection flow and from testing against an Esybox with LV firmware `4.7.20.0:2`. They are not official, and other models or firmware versions may differ.

## Entering local mode

Hold the pump button for about 5 s, until the local-connection icon or blue LED appears. The pump then advertises over BLE as `esyboxV2-<suffix>`. Without the button press it doesn't advertise and won't accept connections.

The session stays open as long as requests keep arriving. The app polls every 5–10 s, and the session drops after about 20 minutes idle.

Observed while in local mode:

- **The pump turns its Wi-Fi off.** It stops answering on the LAN (no ping, no ARP reply) and shows offline in the DAB app and cloud, so a cloud integration reports `unknown`. Wi-Fi-related values in `getparams` (`SignLevel`, `IpExt`, `WSstatus`) read 0 or empty.
- **A central can reconnect without a new button press.** After the ESP32 rebooted (OTA update), it reconnected and resumed reading straight away.
- **A power loss on the pump ends local mode.** The button must be pressed again.

## Security

The link has no pairing, no bonding and no encryption. Requests and responses travel as plain JSON.

### What an eavesdropper sees

BLE connection parameters (access address, CRC init, hop interval, channel map) can be recovered from the air. A passive sniffer can therefore follow a connection that is already open, without waiting for a reconnect and without transmitting anything. Tools such as btlejack do this on cheap hardware.

What the bridge's own traffic exposes:

| Request | When | Exposes |
|---|---|---|
| `getmainserial` | at connect | serial number |
| `configure/settings` | at connect, up to v1.0.1 | Wi-Fi password and installation details, see below |
| `getDUMInfo` | at connect | model and family |
| `paramsDefinitionCompressed` | at connect | the model's generic parameter definition |
| `configure/getparams` | every 8 s | see below |
| `configure/setparam` | on writes | what was changed, and when |

Every `getparams` poll includes:

- **Identifiers:** `ProductSerialNumber` (also used in every request path), `MacWlan`, `ESSID` (the name of the home Wi-Fi network) and firmware versions.
- **Usage:** live flow, pressure, power and pump starts. Together they show when water is used, which reveals when people are home, asleep or away. The Sleep Mode schedule adds a hint of when the household sleeps.
- **Settings:** setpoints, I/O functions, error history. `PW_ModifyPassword` is most likely the PW parameter of the pump's display, the password that locks its menus (0 = none).

`configure/settings` returns, in clear, on the Esybox (LV `4.7.20.0:2`):

```json
{"res": "OK", "value": {"dsyncEnable": "true", "name": "esyboxV2-<suffix>", "country": "IT", "language": "IT",
  "isFirstConfigDone": "true", "installationName": "<name>", "installationDescription": "",
  "installationAddress": "<street address>", "wifiConfigDone": true,
  "wifissid": "<ssid>", "wifipassword": "<password>"}}
```

A sniffer that catches the connect sequence therefore reads the home Wi-Fi password and the installation address. Up to v1.0.1 the bridge requested it at every connection; v1.0.2 doesn't ([#1](https://github.com/VoidElle/dab-esybox-local-bridge/issues/1)). The H2D app still sends it in local mode, as well as `configure/wifi_connection` when Wi-Fi is set up. A DConnect Box 2 answers the same endpoint the same way over HTTP (see `documentation/local http endpoints.txt` in [ankohanse/hass-dab-pumps](https://github.com/ankohanse/hass-dab-pumps)).

The bridge's own secrets (Wi-Fi password, API key, OTA password) never travel over BLE.

### What an active attacker can do

The pump accepts a single connection, from anyone, while local mode is active. Holding that connection only keeps out devices that connect normally:

- **Jamming** the link makes the bridge time out. The pump advertises again, and the first central to connect gets the slot.
- **Hijacking** takes over the open connection: the attacker silences the bridge and keeps the session alive with the pump. The pump never sees a disconnect.

Either way the attacker can write any parameter the local session allows, including `PumpDisable`, the setpoint, and command parameters such as `FactoryDefault`.

Whoever holds the connection can also request `configure/settings` and read the Wi-Fi password, whether or not the bridge requests it.

On the bridge side, both look like a lost link. `Bluetooth Signal` goes `unknown` as soon as the link drops (a weak signal does the same; a bridge reboot or OTA update makes every entity `unavailable` instead), but `Connected` turns off only after 60 s without data, so a takeover shorter than that leaves `Connected` on, and the bridge reconnects when the attacker lets go. A power loss ends local mode and drops any connection, including the attacker's. The pump has an internal battery and keeps running for up to ~15 s after its power is cut, so local mode lasts that long too. The README has a Home Assistant automation that cuts the power through a smart plug when `Bluetooth Signal` goes `unknown`.

## GATT layout

| Role | UUID |
|---|---|
| Service (pump) | `0000ff01-0000-1000-8000-00805f9b34fb` |
| Service (gateways such as DConnect Box 2) | `18f56535-e9d3-49d6-8d56-a6f98484160c` |
| Command characteristic | `0000ff01-0000-1000-8000-00805f9b34fb` (`FF01`) |
| Data characteristic | `0000ff02-0000-1000-8000-00805f9b34fb` (`FF02`) |

Both characteristics are written with response and both notify.

## Requests

A request is a JSON object written to `FF01`:

```json
{"p": "/api/v1/getmainserial", "m": "GET"}
```

The pump acknowledges on `FF01` with the path and a per-request counter `k`:

```json
{"k": 5, "p": "/api/v1/configure/getparams/<serial>"}
```

## Responses

The response body arrives as notifications on `FF02`, in chunks:

```json
{"k": 5, "s": 0, "b": "<slice of JSON text>"}
{"k": 5, "s": 1, "b": "<next slice>"}
{"k": 5, "c": true}
```

To rebuild the response, concatenate the `b` values in `s` order for the same `k`. The frame with `"c": true` marks the end. The result is a JSON document, usually `{"res": "OK", "value": {...}}`.

`k` is a per-session counter that increases with every request, so a response can be matched to its request by the `k` in the `FF01` acknowledgement. A missing `s` index means a lost notification; drop that response and wait for the next poll.

### Response shapes

| Request | Response |
|---|---|
| `getmainserial` | `{"serial": "<serial path>"}`, used in later paths |
| `configure/getparams/<serial>` | `{"res": "OK", "value": {"<param>": <value>, ...}}`, about 140 parameters, ~3.3 KB |
| `configure/paramsDefinitionCompressed?...` | `{"res": "OK", "value": {"version": 35, "base64Payload": "..."}}`, ~6.7 KB |
| `ack` | `{"detail": "OK"}` |

Values in `getparams` are raw integers or strings. A parameter that doesn't apply to the current configuration reads `"h"` (hidden), and one that is disabled reads `"d"`. See [parameters.md](parameters.md) for every parameter, its scale and unit.

When the pump sends the large `paramsDefinitionCompressed` document (base64 gzip in `value.base64Payload`), you must reply with `{"p":"/api/v1/ack","m":"GET"}`. Otherwise the stream stops.

## Parameter definition document

Decoding `base64Payload` (base64, then gzip) gives a ~60 KB JSON document that describes every parameter of the model. It's the same document the H2D app uses to build its screens.

```json
{
  "name": "Esybox_V2_V1.0.0",
  "version": 35,
  "metadata": {
    "family": "esyboxV2",
    "ProductName": "Esybox",
    "groupsApp": ["Status", "Data", "Setpoint", "Consumption", "Comfort", "..."],
    "params": [
      {"name": "SP_SetpointPressureBar", "type": "measure", "unit": "bar", "weight": 0.1,
       "min": 1, "max": 6, "change": ["INSTALLER", "SERVICE", "R&D", "LOCALINSTALLER"],
       "groupApp": "Setpoint"},
      {"name": "SleepModeEnable", "type": "enum", "values": [[0, "Disable"], [1, "Enable"]],
       "change": ["CUSTOMER", "INSTALLER", "SERVICE", "R&D", "LOCALINSTALLER"]}
    ],
    "errors_descriptor": {"pump_status_param": "SystemStatus", "last_error_param": "LatestError",
                          "clear_errors_param_name": "RF_EraseHistoricalFault", "clear_errors_param_value": "1"},
    "consumptions_parameters": {"actual_energy": ["Actual_Period_Energy_Counter"], "last_flow": ["Last_Period_Flow_Counter"]}
  }
}
```

Fields of each parameter:

| Field | Meaning |
|---|---|
| `type` | `measure` (number), `enum` (coded value) or `label` (text) |
| `weight` | Scale: real value = raw × weight |
| `unit`, `min`, `max` | Unit and allowed range of the real value |
| `values` | For enums: `[code, label]` or `[code, label, severity]`, where severity is `error`, `warning`, `info` or `hidden` |
| `change` | Roles allowed to write it; missing means read-only. Roles: `CUSTOMER`, `INSTALLER`, `SERVICE`, `R&D`, `LOCALINSTALLER` |
| `view` | Roles that see it in the app |
| `groupApp` | Screen in the app |

The definition doesn't cover every parameter in `getparams`. For example `TotalEnergy`, `PartialEnergy` and `SV_SupplyVoltage` are missing, and their scales have to be inferred.

The enum labels in `common/dab_esybox.h` were generated from version 35 of this document for `esybox_40_80_maxiCPU`. For another model, log the decoded document and regenerate the tables from its `values` fields.

## Write handshake (POST)

1. Write the POST request to `FF01`:
   ```json
   {"p": "/api/v1/configure/setparam/<serial>", "m": "POST"}
   ```
2. Wait for the `FF01` notification with the same `p`, and read its token `k`.
3. Write the body to `FF02`. `b` is the parameter object serialized as a **JSON string**:
   ```json
   {"k": 41, "b": "{\"SP_SetpointPressureBar\":30}", "c": true}
   ```

Values use the pump's raw units. For example, `SP_SetpointPressureBar` is in 0.1 bar, so `30` means 3.0 bar. The new value appears in the next `getparams` read.

If the pump is still streaming a previous response (for example a `getparams` poll), it does not hand out a token and answers on `FF01` with an error instead:

```json
{"e": "SERVING_PREVIOUS_REQUEST", "p": "/api/v1/configure/setparam/<serial>"}
```

Send the POST request again after a short wait; the bridge retries up to 3 times, 4 s apart.

Keep only one POST in flight at a time: the `FF01` acknowledgement carries just the path and token, so two pending writes to the same path can't be told apart. If no token arrives within a few seconds, drop the write and retry.

### Command parameters

Some writable parameters are one-shot commands rather than settings. You write a code and the pump acts on it. Reads return 0, or `--`.

| Parameter | Write | Effect |
|---|---|---|
| `PowerShowerCommand` | 1 / 2 | Start / stop Power Shower. While active, `PowerShowerCountdown` reads the remaining seconds instead of `h`. |
| `PumpDisable` | 1 / 2 | Enable / disable the pump |
| `IdentifyDevice` | 1 | Identify the pump |
| `ErasePartialFlowCounter` | 1 | Reset `FCp_Partial_Delivered_Flow_mc` |
| `ErasePartialEnergyCounter` | 1 | Reset `PartialEnergy` |
| `ResetActualFault` | 1 | Reset the current fault |
| `RF_EraseHistoricalFault` | 1 | Clear the error history (`Error1`–`Error8`) |

`FactoryDefault` and `UpdateFirmware` are also commands. Don't write them.

### Roles

The local session accepted a write to `SP_SetpointPressureBar`, which needs the `INSTALLER` role, so it seems to run with at least installer rights. Writes to parameters limited to `R&D` / `LOCALINSTALLER` haven't been tested.

## Connect sequence

The H2D app uses this order:

1. `GET /api/v1/getmainserial` returns `{"serial": "..."}`
2. `GET /api/v1/configure/settings` (exposes the Wi-Fi password, see [Security](#security))
3. `GET /api/v1/getDUMInfo/<serial>` returns `style`, `family`, …
4. `GET /api/v1/configure/paramsDefinitionCompressed?doc=<style>&version=0`, then ACK
5. Every 8 s: `GET /api/v1/configure/getparams/<serial>`

Since v1.0.2 the bridge skips step 2. Not every step is required: the pump has served `getparams` without step 2, and also when step 4 was refused with `SERVING_PREVIOUS_REQUEST` because a poll got there first.


## Known endpoints

| Kind | Endpoints |
|---|---|
| Read | `getmainserial`, `getDUMInfo/<serial>`, `configure/getparams/<serial>`, `configure/settings`, `configure/uom`, `configure/isFirstConfigDone`, `inventory`, `regdb`, `getdynwizards`, `getConsumptionEstimation` |
| Write | `configure/setparam/<serial>`, `configure/settime`, `configure/region`, `configure/renameDevice`, `configure/contacts` |
| Network | `services` (Wi-Fi scan), `configure/scan`, `connect`, `configure/wifi_connection`, `configure/enable/hotspot`, `configure/hotspotStatus`, `dconnect/enable` |
| Session | `ack`, `closesession` |

All endpoints are prefixed with `/api/v1/`.
