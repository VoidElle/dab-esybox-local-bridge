<div align="center">
  <img src="./assets/banner.png" alt="DAB Esybox Local Bridge: Home Assistant control over Bluetooth. No cloud, no maintenance outages." width="100%">
  <br><br>
  <a href="https://esphome.io"><img src="https://img.shields.io/badge/ESPHome-2026.11-000000?style=flat-square&logo=esphome&logoColor=white" alt="ESPHome"></a>
  <a href="https://www.home-assistant.io"><img src="https://img.shields.io/badge/Home%20Assistant-native%20API-41BDF5?style=flat-square&logo=home-assistant&logoColor=white" alt="Home Assistant"></a>
  <a href="#hardware"><img src="https://img.shields.io/badge/ESP32-classic%20%7C%20S3%20%7C%20C2%20%7C%20C3%20%7C%20C5%20%7C%20C6%20%7C%20C61-E7352C?style=flat-square&logo=espressif&logoColor=white" alt="ESP32"></a>
  <br>
  <a href="docs/protocol.md"><img src="https://img.shields.io/badge/link-Bluetooth%20LE-0082FC?style=flat-square&logo=bluetooth&logoColor=white" alt="Bluetooth LE"></a>
  <a href="#why"><img src="https://img.shields.io/badge/cloud-not%20required-2ea44f?style=flat-square" alt="No cloud"></a>
  <a href="https://github.com/VoidElle/dab-esybox-local-bridge/actions/workflows/compile.yml"><img src="https://img.shields.io/github/actions/workflow/status/VoidElle/dab-esybox-local-bridge/compile.yml?branch=main&style=flat-square&label=build" alt="build"></a>
  <a href="https://github.com/VoidElle/dab-esybox-local-bridge/releases"><img src="https://img.shields.io/github/v/release/VoidElle/dab-esybox-local-bridge?style=flat-square&label=version" alt="version"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/VoidElle/dab-esybox-local-bridge?style=flat-square" alt="license"></a>
  <a href="https://github.com/VoidElle/dab-esybox-local-bridge/stargazers"><img src="https://img.shields.io/github/stars/VoidElle/dab-esybox-local-bridge?style=flat-square" alt="stars"></a>
  <a href="https://github.com/VoidElle/dab-esybox-local-bridge/commits/main"><img src="https://img.shields.io/github/last-commit/VoidElle/dab-esybox-local-bridge?style=flat-square" alt="last commit"></a>
</div>

> **Disclaimer:** this is an unofficial, community-developed project. It is not affiliated with, endorsed by, or supported by DAB Pumps S.p.A. All product names and trademarks are the property of their respective owners. Use at your own risk, especially when writing parameters.

Local Bluetooth (BLE) bridge between a **DAB Esybox** pump and **Home Assistant**, running on an ESP32 with [ESPHome](https://esphome.io). Monitoring and control work without the DAB cloud.

```
Esybox  <-- BLE -->  ESP32 (ESPHome)  <-- Wi-Fi / native API -->  Home Assistant
```

> [!WARNING]
> **The local BLE protocol has no authentication and no encryption.** There is no PIN and no pairing. Anyone within Bluetooth range can read the traffic with a cheap sniffer, and the pump obeys whoever holds its single connection.
>
> - **What can be read:** every reading, every 8 s, including live water flow, which shows when people are home; the serial number and the pump's Wi-Fi MAC and network name. Up to v1.0.1 the bridge also requested `configure/settings` at every connection, and on the Esybox that response holds the **Wi-Fi password** and the installation's name and address in clear. v1.0.2 no longer requests it: update, and if you ran an older version consider changing your Wi-Fi password ([#1](https://github.com/VoidElle/dab-esybox-local-bridge/issues/1)). The H2D app still requests it in local mode.
> - **Reading is silent:** a sniffer can follow the connection while it is open, without disconnecting the bridge. Neither the bridge nor the pump can tell.
> - **Taking over the connection:** while the bridge is connected, other devices can't connect normally, but that is not a protection. Public tools can jam the link or take over the connection. Whoever holds it can send any command the bridge can, and can request `configure/settings` to read the Wi-Fi password, whatever version the bridge runs.
> - **Detection:** limited. `Connected` turns off only after 60 s without data from the pump, so a takeover that ends sooner doesn't change it: the bridge reconnects on its own. The only trace of a short drop is `Bluetooth Signal` going `unknown` for a moment while the bridge itself stays online. A weak signal, or a reboot or OTA update of the bridge, does the same, so it is a hint, not proof. A longer takeover turns `Connected` off; [set up a notification](#get-notified-when-the-link-drops).
> - **Response:** a power loss ends local mode and drops any connection. Put the pump on a smart plug and let Home Assistant cut its power the moment `Bluetooth Signal` goes `unknown` ([example](#cut-power-when-the-link-drops)). This shortens an attack but doesn't prevent it: the pump has an internal battery and stays on for up to ~15 s after its power is cut, and an attacker can read the Wi-Fi password in that time. A weak signal or an update of the bridge also cuts the power, and afterwards the bridge stays offline until you press the pump's button again.
>
> How much this matters depends on who is within range: little in a detached house, more in a flat or near a street. See [Security](docs/protocol.md#security).

## Why

This project was inspired by [ankohanse/hass-dab-pumps](https://github.com/ankohanse/hass-dab-pumps), an excellent Home Assistant integration for DAB pumps via the H2D / DConnect cloud.

That integration depends on the DAB Pumps servers, and those go into maintenance regularly (often twice a month). During that time every entity becomes `unknown` and the pump can't be controlled. For my use case I need **reliable local communication**, so this project talks to the pump directly over BLE. It uses the same local-connection mechanism as the official H2D app, and no internet is involved.

## What works

Every 8 s the bridge reads the full parameter set the pump exposes locally, the same data the cloud integration shows (about 80 entities):

- **Sensors:** pressure, flow, speed, power, current, voltage, heatsink temperature, total/partial/monthly water and energy, starts, saving, power-on and run time, pump and system status, Power Shower and Sleep Mode pressure and remaining time.
- **Controls:** pressure setpoint (SP), restart pressure drop (RP), pump enable/disable, Power Shower (on/off, boost, duration), Sleep Mode (on/off, reduction, start time, duration).
- **Buttons:** identify, reset partial energy/flow counters, reset current fault, clear error history.
- **Diagnostics:** firmware versions and status, latest error, installer settings (AE, AF, AY, IC, NC, I1–I4, O1–O2, GI, GP, LA, MS, OD, PR, RM, T2, TB, ET), stored Wi-Fi settings and memory info, error history with dates, latest error time.
- **Link health:** a `Connected` sensor and the Bluetooth signal strength (RSSI). After 60 s without data from the pump, `Connected` turns off and all readings go `unknown`, so stale values never look current.

Writes are confirmed by the pump in its next read, about 8 s later. Enum labels come from the pump's own parameter definition (`common/dab_esybox.h`, generated from version 35 for `esybox_40_80_maxiCPU`); codes it doesn't list, such as some error numbers, show as the raw number.

## Compatibility

**Confirmed working on Esybox firmware LV `4.7.20.0:2`** (HV `1.51.0.0:4`, D+ `1.0.18:7`). That is the only pump tested so far:

| Pump | Product type | Model style | LV firmware | HV firmware | D+ firmware | Params definition | Status |
|---|---|---|---|---|---|---|---|
| Esybox (BLE name `esyboxV2-…`) | e.sybox 1.5 KW | `esybox_40_80_maxiCPU` | `4.7.20.0:2` | `1.51.0.0:4` | `1.0.18:7` | v35 | Reads OK, setpoint write OK, other writes untested |

**Esybox Mini (V2/V3): untested.** It uses the same Bluetooth local mode (button held 5 s, BLE name `esyminiV2-…`), so the bridge may connect, but its parameter set differs from the Esybox. It shares most readings and controls (pressure, flow, power, speed, setpoint, Power Shower, Sleep Mode, this month's counters), but it lacks `RP_PressureFallToRestartBar`, `LatestError`, `SO_PumpRunSeconds`, last month's counters, the I/O functions (I1–I4, O1–O2), `AF_AntiFreeze` and `PR_RemotePressureSensor`. Those entities would stay `unknown`. Enum codes and writes are unverified.

Other models or firmware versions may use different parameters or codes. If you try another one, please open an issue with the pump model, its firmware versions (the *LV Version*, *HV Version* and *D+ Version* entities) and what worked.

## Limitations (read this first)

- **A physical button press is required.** The pump only accepts a local BLE connection after you hold its button for about 5 s, until the local-connection icon or blue LED appears. No remote way to trigger this is known; reboot, "Identify" and power-cycling don't work.
- **The session must be kept alive.** The 8 s polling does this. The pump drops the session after about 20 minutes without requests.
- **After a pump power loss, you press the button again.** `Connected` turns off when that happens; see [Get notified when the link drops](#get-notified-when-the-link-drops).
- **Range.** BLE range is short, so keep the ESP32 within a few metres of the pump. Aim for a *Bluetooth Signal* better than -75 dBm.
- **Local mode turns the pump's Wi-Fi off.** While the bridge is connected the pump drops off the network and shows offline in the DAB app and cloud, so the cloud integration reports `unknown` until local mode ends. With Wi-Fi on, the pump exposes no open TCP ports, so BLE is the only local path for this model.

## Hardware

Any ESP32 with both Wi-Fi and Bluetooth LE works. Pick the file for your chip:

| Chip | Config file | Notes |
|---|---|---|
| ESP32 (WROOM-32, WROVER) | `dab-esybox-esp32.yaml` | Tested on real hardware |
| ESP32-S3 | `dab-esybox-esp32-s3.yaml` | PSRAM optional, see the comment in the file |
| ESP32-C3 | `dab-esybox-esp32-c3.yaml` | |
| ESP32-C5 | `dab-esybox-esp32-c5.yaml` | |
| ESP32-C6 | `dab-esybox-esp32-c6.yaml` | |
| ESP32-C61 | `dab-esybox-esp32-c61.yaml` | |
| ESP32-C2 (ESP8684) | `dab-esybox-esp32-c2.yaml` | Least RAM, tightest fit |

All configs compile; only the classic ESP32 has been tested against a pump. Every file sets `flash_size: 4MB`, which works on any module. Change it if you want to use more flash.

**Not supported:** ESP32-S2 (no Bluetooth), ESP32-H2, H4 and P4 (no built-in Wi-Fi), and ESP32-S31 (not yet in the ESP-IDF version ESPHome uses).

**Enclosure.** Use a plastic one, never metal, and keep it away from water.

The shared logic lives in `common/dab-esybox.yaml`. The chip files only pick the chip.

## Installation

### 1. What you need

- An ESP32 board from the [Hardware](#hardware) table, and a USB **data** cable. Many cheap cables only charge; if the board doesn't show up on your computer, try another cable.
- The USB-serial driver for your board, if your OS doesn't already have it: **CP210x** (Silicon Labs) or **CH340/CH341** (WCH), depending on the chip printed next to the USB port. Boards with native USB (S3, C3, C5, C6, C61) usually need none.
- ESPHome, either way:
  - **On your computer:** `pip install esphome` (or `uv tool install esphome` / `pipx install esphome`).
  - **In Home Assistant:** the *ESPHome Device Builder* add-on.
- Home Assistant on the same network as the ESP32.

### 2. Get the config

**Option A: remote package (recommended).** No clone needed, and updates are a version bump. Create a folder with one file, `dab-esybox.yaml`:

```yaml
packages:
  dab_esybox:
    url: https://github.com/VoidElle/dab-esybox-local-bridge
    ref: v1.0.2 # pin a release; see Releases on GitHub
    files: [common/dab-esybox.yaml]

esp32:
  variant: esp32 # esp32, esp32s3, esp32c2, esp32c3, esp32c5, esp32c6 or esp32c61
  flash_size: 4MB
  framework:
    type: esp-idf
```

With the Home Assistant add-on, create a new device, choose *Skip*, and paste this as its configuration.

**Option B: clone the repository.**

```bash
git clone https://github.com/VoidElle/dab-esybox-local-bridge.git
```

```bash
cd dab-esybox-local-bridge
```

Then use the `dab-esybox-<chip>.yaml` file for your chip. With the add-on, copy the `common/` folder and that file into `/config/esphome/`, keeping `common/` next to it.

### 3. Create `secrets.yaml`

```bash
cp secrets.example.yaml secrets.yaml
```

Fill in:

| Key | Value |
|---|---|
| `wifi_ssid`, `wifi_password` | Your 2.4 GHz Wi-Fi |
| `api_key` | Output of `openssl rand -base64 32`. Home Assistant asks for it when adding the device. |
| `ota_password` | Any password, used for later wireless updates |
| `esybox_mac` | The pump's Bluetooth MAC, see the next step |

With the add-on, put these keys in the add-on's own *Secrets* file instead.

### 4. Find the pump's Bluetooth MAC

The pump only advertises over Bluetooth while it's in local mode:

1. Hold the pump button for about 5 s, until the local-connection icon or blue LED appears.
2. Scan for a device named `esyboxV2-XXXXX` and note its MAC address:
   - **With a phone:** use an app such as nRF Connect.
   - **With the ESP32:** flash it once with a placeholder MAC such as `00:00:00:00:00:00`, then temporarily add this to `esp32_ble_tracker:` in `common/dab-esybox.yaml` and watch the logs:
     ```yaml
     esp32_ble_tracker:
       on_ble_advertise:
         - then:
             - lambda: |-
                 if (x.get_name().rfind("esybox", 0) == 0)
                   ESP_LOGI("ble_scan", "%s rssi=%d %s", x.address_str().c_str(), x.get_rssi(), x.get_name().c_str());
     ```

On the tested unit, the Bluetooth MAC was the pump's Wi-Fi MAC minus one. Put it in `esybox_mac`.

### 5. First flash over USB

Connect the board and run (`dab-esybox.yaml` with option A, or the file for your chip with option B):

```bash
esphome run dab-esybox.yaml
```

Pick the serial port when asked. The first build takes several minutes. If the upload doesn't start, hold the board's **BOOT** button while it connects.

With the add-on: open the device, choose *Install → Plug into this computer*, and follow the browser steps.

Later updates go over Wi-Fi, so the board can stay next to the pump:

```bash
esphome run dab-esybox.yaml --device dab-esybox.local
```

### 6. Place the ESP32 and pair with the pump

1. Power the ESP32 within a few metres of the pump, in a plastic enclosure.
2. Put the pump in local mode: hold the button for about 5 s.
3. The ESP32 connects on its own within a few seconds and starts reading every 8 s. In the logs you should see `serial ...`, then `getparams` responses.
4. Check the signal: aim for an RSSI better than -75 dBm. Move the ESP32 closer if values drop out.

While the bridge is connected, the pump turns its Wi-Fi off and shows offline in the DAB app and cloud.

Restarting or updating the ESP32 doesn't need a new button press. A power loss on the **pump** does.

### 7. Add it to Home Assistant

Home Assistant usually discovers the device on its own. If not, go to **Settings → Devices & services → Add integration → ESPHome**, and enter `dab-esybox.local` (or the ESP32's IP) and the `api_key`.

### Get notified when the link drops

The pump needs a button press after a power loss, and you won't notice otherwise. This Home Assistant automation sends a notification when the bridge has had no data for 10 minutes. Adjust the entity ID and the notify service to yours.

```yaml
alias: Esybox local link down
triggers:
  - trigger: state
    entity_id: binary_sensor.dab_esybox_connected
    to: "off"
    for: "00:10:00"
actions:
  - action: notify.notify
    data:
      title: Esybox offline
      message: >-
        The ESP32 has lost the pump. If the pump lost power, hold its button
        for 5 s to re-enable local mode.
mode: single
```

### Tell a dropped link from a bridge restart

Two entities show what happened to the link:

| What you see | What happened |
|---|---|
| `Bluetooth Signal` goes `unknown`; the other entities stay available | The Bluetooth link to the pump dropped while the bridge stayed online: weak signal, the pump lost power, or someone took over the connection |
| Every entity goes `unavailable`, then comes back | The bridge restarted (OTA update, reboot, power loss), or its connection to Home Assistant dropped for a moment |
| `Connected` turns `off` | No data from the pump for 60 s. A drop shorter than that leaves `Connected` on, because the bridge reconnects on its own |

`Bluetooth Signal` reacts within a second, `Connected` only after 60 s.

### Cut power when the link drops

A power loss ends local mode and drops any connection, including an attacker's. With the pump on a smart plug, this automation turns the plug off as soon as `Bluetooth Signal` goes `unknown` while the bridge stays online, waits a minute, and turns it back on. It acts immediately, because an attacker needs only a few seconds to read the Wi-Fi password. It ignores changes coming from `unavailable`, so a short drop of the bridge's connection to Home Assistant doesn't trigger it, but an OTA update or a reboot of the bridge can: disable the automation before updating. The minute off covers the pump's internal battery, which keeps it running for up to ~15 s.

Before you enable it:

- **Fix the signal first.** Any drop triggers it, including one caused by a weak signal, and afterwards the bridge stays offline until you hold the pump's button for 5 s. Keep `Bluetooth Signal` better than -75 dBm and check its history for `unknown` periods.
- The pump gives no pressure while the plug is off. Use a plug rated for the pump's power (the e.sybox draws up to 1.5 kW).
- It doesn't react while the bridge itself is offline.

Adjust the entity IDs and the notify service to yours.

```yaml
alias: Esybox link dropped, cut power
triggers:
  - trigger: state
    entity_id: sensor.dab_esybox_bluetooth_signal
    to: "unknown"
    not_from: ["unavailable", "unknown"]
actions:
  - action: switch.turn_off
    target:
      entity_id: switch.esybox_plug
  - delay: "00:01:00"
  - action: switch.turn_on
    target:
      entity_id: switch.esybox_plug
  - action: notify.notify
    data:
      title: Esybox power-cycled
      message: >-
        The Bluetooth link to the pump dropped, so the pump was power-cycled
        to end local mode. Hold its button for 5 s to reconnect the bridge.
mode: single
```

### Troubleshooting

| Symptom | Fix |
|---|---|
| Board not detected on USB | Use a data cable, install the CP210x/CH340 driver, avoid USB hubs and docks |
| ESP32 never connects to the pump | Pump not in local mode (press the button again), wrong `esybox_mac`, or too far away |
| Values go `unknown` after a while | Weak signal or the pump left local mode; move closer and press the button again |
| Pump offline in the DAB app | Expected while the bridge is connected |

## Protocol

- [docs/protocol.md](docs/protocol.md): BLE service and characteristics, request and response framing, the write handshake, command parameters, the parameter definition document, and observed session behavior.
- [docs/parameters.md](docs/parameters.md): every pump parameter with its type, unit, scale, range, who can write it, enum values, and the Home Assistant entity it maps to.
