# Changelog

## v1.0.0 - 2026-11-28

First release.

- Local BLE bridge for DAB Esybox on ESPHome: reads every pump parameter every 8 s, about 80 entities (sensors, controls, buttons, diagnostics), the same data the DAB cloud integration shows.
- Writes: pressure setpoint (tested), restart pressure, pump enable, Power Shower, Sleep Mode, counter and fault resets.
- Enum labels taken from the pump's own parameter definition (version 35).
- `Connected` sensor, Bluetooth signal sensor, error history and latest error time.
- Readings are cleared after 60 s without data, so stale values never look current.
- Configs for ESP32, S3, C2, C3, C5, C6 and C61, compiled in CI.
- Can be installed as a remote ESPHome package, no clone needed.
