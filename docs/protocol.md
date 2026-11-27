# Esybox local BLE protocol

These notes come from observing the H2D app's local-connection flow and from testing against an Esybox with LV firmware `4.7.20.0:2`. They are not official, and other models or firmware versions may differ.

## Entering local mode

Hold the pump button for about 5 s, until the local-connection icon or blue LED appears. The pump then advertises over BLE as `esyboxV2-<suffix>`. Without the button press it doesn't advertise and won't accept connections.

The session stays open as long as requests keep arriving. The app polls every 5–10 s, and the session drops after about 20 minutes idle.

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

When the pump sends the large `paramsDefinitionCompressed` document (base64 gzip in `value.base64Payload`), you must reply with `{"p":"/api/v1/ack","m":"GET"}`. Otherwise the stream stops.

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

## Connect sequence

This is the same order the app uses. The pump is sensitive to the sequence.

1. `GET /api/v1/getmainserial` returns `{"serial": "..."}`
2. `GET /api/v1/configure/settings`
3. `GET /api/v1/getDUMInfo/<serial>` returns `style`, `family`, …
4. `GET /api/v1/configure/paramsDefinitionCompressed?doc=<style>&version=0`, then ACK
5. Every 8 s: `GET /api/v1/configure/getparams/<serial>`

In the responses, a value of `"h"` means the parameter is hidden and `"d"` means it is disabled.

## Known endpoints

| Kind | Endpoints |
|---|---|
| Read | `getmainserial`, `getDUMInfo/<serial>`, `configure/getparams/<serial>`, `configure/settings`, `configure/uom`, `configure/isFirstConfigDone`, `inventory`, `regdb`, `getdynwizards`, `getConsumptionEstimation` |
| Write | `configure/setparam/<serial>`, `configure/settime`, `configure/region`, `configure/renameDevice`, `configure/contacts` |
| Network | `services` (Wi-Fi scan), `configure/scan`, `connect`, `configure/wifi_connection`, `configure/enable/hotspot`, `configure/hotspotStatus`, `dconnect/enable` |
| Session | `ack`, `closesession` |

All endpoints are prefixed with `/api/v1/`.
