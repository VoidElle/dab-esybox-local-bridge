# esphome-dab-esybox

Local Bluetooth (BLE) bridge between a **DAB Esybox** pump and **Home Assistant**, running on an ESP32 with [ESPHome](https://esphome.io). Monitoring and control work without the DAB cloud.

```
Esybox  <-- BLE -->  ESP32 (ESPHome)  <-- Wi-Fi / native API -->  Home Assistant
```

## Why

This project was inspired by [ankohanse/hass-dab-pumps](https://github.com/ankohanse/hass-dab-pumps), an excellent Home Assistant integration for DAB pumps via the H2D / DConnect cloud.

That integration depends on the DAB Pumps servers, and those go into maintenance regularly (often twice a month). During that time every entity becomes `unknown` and the pump can't be controlled. For my use case I need **reliable local communication**, so this project talks to the pump directly over BLE. It uses the same local-connection mechanism as the official H2D app, and no internet is involved.

## What works

Tested on an Esybox with LV firmware `4.7.20.0:2` / HV `1.51.0.0:4`, on a classic ESP-WROOM-32 DevKit.

Every 8 s the bridge reads the full parameter set the pump exposes locally, the same data the cloud integration shows (about 80 entities):

- **Sensors:** pressure, flow, speed, power, current, voltage, heatsink temperature, total/partial/monthly water and energy, starts, saving, power-on and run time, pump and system status, Power Shower and Sleep Mode pressure and remaining time.
- **Controls:** pressure setpoint (SP), restart pressure drop (RP), pump enable/disable, Power Shower (on/off, boost, duration), Sleep Mode (on/off, reduction, start time, duration).
- **Buttons:** identify, reset partial energy/flow counters, reset current fault, clear error history.
- **Diagnostics:** firmware versions and status, latest error, installer settings (AE, AF, AY, IC, NC, I1–I4, O1–O2, GI, GP, LA, MS, OD, PR, RM, T2, TB, ET), stored Wi-Fi settings and memory info.

Writes are confirmed by the pump in its next read, about 8 s later. Enum labels come from the pump's own parameter definition (`dab_esybox.h`, generated from version 35 for `esybox_40_80_maxiCPU`); codes it doesn't list, such as some error numbers, show as the raw number.

## Limitations (read this first)

- **A physical button press is required.** The pump only accepts a local BLE connection after you hold its button for about 5 s, until the local-connection icon or blue LED appears. No remote way to trigger this is known; reboot, "Identify" and power-cycling don't work.
- **The session must be kept alive.** The 8 s polling does this. The pump drops the session after about 20 minutes without requests.
- **After a pump power loss, you press the button again.**
- **Range.** BLE range is short, so keep the ESP32 within a few metres of the pump. Aim for an RSSI better than -75 dBm.
- **Local mode turns the pump's Wi-Fi off.** While the bridge is connected the pump drops off the network and shows offline in the DAB app and cloud, so the cloud integration reports `unknown` until local mode ends. With Wi-Fi on, the pump exposes no open TCP ports, so BLE is the only local path for this model.
- **Unofficial.** This is not affiliated with or endorsed by DAB Pumps. Use at your own risk, especially when writing parameters.

## Hardware

- **Any ESP32 with Bluetooth.** Tested on ESP-WROOM-32 (`esp32dev`). An ESP32-S3 N16R8 config is the default in `dab-esybox.yaml`.
- **Avoid** ESP32-S2 (no Bluetooth) and ESP32-H2 (no Wi-Fi).
- **Enclosure.** Use a plastic one, never metal, and keep it away from water.

## Setup

1. Copy `secrets.example.yaml` to `secrets.yaml` and fill it in. Generate the API key with:
   ```bash
   openssl rand -base64 32
   ```
2. Pick the config for your board:
   - `dab-esybox.yaml`: ESP32-S3 DevKitC-1 N16R8 (octal PSRAM)
   - `dab-esybox-wroom32.yaml`: classic ESP-WROOM-32 DevKit
3. Flash it over USB:
   ```bash
   esphome run dab-esybox-wroom32.yaml
   ```
4. Place the ESP32 near the pump and hold the pump button for about 5 s. The ESP32 connects on its own.
5. Add the device in Home Assistant under Settings → Devices & services. Use `api_key` as the encryption key.

### Find the pump MAC

The pump advertises as `esyboxV2-XXXXX` only while it's in local mode, after the button press.

- **With a phone:** scan with an app like nRF Connect.
- **With the ESP32:** temporarily add this to `esp32_ble_tracker:` and watch the logs:
  ```yaml
  esp32_ble_tracker:
    on_ble_advertise:
      - then:
          - lambda: |-
              if (x.get_name().rfind("esybox", 0) == 0)
                ESP_LOGI("ble_scan", "%s rssi=%d %s", x.address_str().c_str(), x.get_rssi(), x.get_name().c_str());
  ```

On the tested unit, the BLE MAC was the Wi-Fi MAC minus one.

## Protocol

See [docs/protocol.md](docs/protocol.md) for the BLE service and characteristics, the request and response framing, and the write handshake.
