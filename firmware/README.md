# AirGuard 300 Firmware

Firmware for AirGuard 300 Rev.1, an ESP32-S3 based safety, filtration and chamber-control controller for enclosed 3D printers.

The firmware is intended to be standalone-first and printer-agnostic. SnapMaker U1 is the first official profile, not a hardcoded limitation.

Project positioning:

```text
AirGuard 300: open safety, air-quality and chamber-control firmware for enclosed 3D printers.
AirGuard 300 - built to be the safest open chamber-heating controller for enclosed 3D printers.
Safety-first open firmware for chamber heating, filtration and air monitoring.
```

## Architecture Direction

- ESP-IDF based firmware.
- Fixed board definition for AirGuard 300 Rev.1.
- Hard safety limits compiled into firmware.
- Printer and installation profiles validated before activation.
- Local REST/WebSocket API for web UI, mobile apps and integrations.
- No raw GPIO or unsafe direct hardware API.

## Core Documents

- `docs/SAFETY_MODEL.md`
- `docs/PROFILE_SCHEMA.md`
- `docs/API_CONTRACT.md`
- `docs/PROJECT_DECISIONS.md`
- `docs/BUZZER_POLICY.md`
- `docs/BOARD_PIN_MAP.md`
- `docs/FIRST_ASSEMBLY_SEQUENCE.md`
- `docs/CURRENT_DOUT_VOLTAGE_DIVIDER_WORKAROUND.md`
- `docs/FAN_PWM_OPEN_DRAIN_WORKAROUND.md`
- `docs/TCA9555_EXTERNAL_IO_SAFETY.md`
- `docs/EXTERNAL_MODULE_BRINGUP_CHECKLIST.md`
- `docs/REV1_HARDWARE_FIRMWARE_AUDIT_2026-07-17.md`
- `docs/FIRMWARE_PROGRESS_2026-07-17_NIGHT.md`

These documents define what firmware may and may not allow. Code should follow them rather than adding shortcuts around the safety layer.

## First Implementation Target

Initial firmware should implement:

1. Board pin map and safe boot states.
2. Serial diagnostic mode.
3. Config validator skeleton.
4. Capabilities and limits model.
5. Time-limited test commands.
6. No automatic SSR/relay activation.
7. First-boot Wi-Fi setup AP with captive portal at `http://10.10.10.1`.
8. Operation Plan Engine skeleton for time-bounded heating/filtering cycles.
9. Buzzer feedback driver and safety alert patterns.

## Implemented So Far

- Board pin map and safe boot states.
- NVS-backed factory-safe profile.
- Profile validator with compiled hard limits.
- Safety controller state machine skeleton.
- Buzzer feedback driver.
- Minimal setup AP and HTTP status portal.
- Local JSON status serializer for the future REST/WebSocket API.

High-risk outputs remain off unless the safety controller explicitly allows them.

## License Direction

Firmware is intended to use Apache License 2.0 with a `NOTICE` file preserving attribution to the original AirGuard 300 project.
