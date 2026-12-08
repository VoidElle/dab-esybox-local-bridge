# Changelog

## v1.0.2 - 2026-12-08

- Security: the bridge no longer requests `configure/settings` when it connects. On the Esybox that response contains the Wi-Fi SSID and password, the installation name and the installation address in clear, and BLE traffic is unencrypted. The bridge never used it. Tested on the pump: serial, model and `getparams` still work. If you ran an earlier version, consider changing your Wi-Fi password ([#1](https://github.com/VoidElle/dab-esybox-local-bridge/issues/1)).
- Docs: Security section in `docs/protocol.md`, and a rewritten BLE warning in the README. New Home Assistant example: power-cycle the pump through a smart plug when the link drops, which ends local mode.

## v1.0.1 - 2026-12-03

- Fix: the ESP32 sent "stop Power Shower" and could switch Sleep Mode off every time it booted. Switches no longer write at boot, and writes are skipped until the pump session is up.
- Fix: writes were sometimes lost when they collided with the 8 s poll (`SERVING_PREVIOUS_REQUEST`). They are now retried up to 3 times, and the write queue no longer waits a fixed 10 s per write.
- Tested on the pump: Sleep Mode on/off, reduction, duration and start time.

## v1.0.0 - 2026-11-28

First release.

- Local BLE bridge for DAB Esybox on ESPHome: reads every pump parameter every 8 s, about 80 entities (sensors, controls, buttons, diagnostics), the same data the DAB cloud integration shows.
- Writes: pressure setpoint (tested), restart pressure, pump enable, Power Shower, Sleep Mode, counter and fault resets.
- Enum labels taken from the pump's own parameter definition (version 35).
- `Connected` sensor, Bluetooth signal sensor, error history and latest error time.
- Readings are cleared after 60 s without data, so stale values never look current.
- Configs for ESP32, S3, C2, C3, C5, C6 and C61, compiled in CI.
- Can be installed as a remote ESPHome package, no clone needed.
