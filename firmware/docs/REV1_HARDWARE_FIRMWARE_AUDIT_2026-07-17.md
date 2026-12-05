# Rev.1 Hardware/Firmware Audit - 2026-07-17

Scope:

- AirGuard 300 Rev.1 KiCad source v0_77.
- Firmware board map and capability model.
- External module voltage risks.
- Safe boot behavior.

## Result

No new PCB-production blocker was found during this firmware/hardware alignment
audit.

KiCad DRC was run against:

```text
KiCad_Project_AirGuard_300_Rev1/AirGuard_300_Rev1.kicad_pcb
```

Result:

- 0 unconnected items.
- 23 warnings.
- No DRC clearance/short/open production blocker in the report.

The 23 warnings are library/footprint-library warnings, such as footprint
library mismatch and missing local library entry for the mounting-hole footprint.
They are not electrical shorts, missing routes or PCBWay-style copper clearance
errors.

DRC report:

```text
build/airguard300_v0_77_drc_report.json
```

Firmware build result:

- ESP-IDF build passed.
- Target: ESP32-S3.
- Flash size: 8 MB.
- Binary: `build/airguard300.bin`.

## Confirmed Safe-Boot Outputs

The current firmware configures only these outputs at boot:

| Output | GPIO | Safe boot state |
| --- | ---: | --- |
| SSR | GPIO4 | OFF / low |
| Relay / heater enable | GPIO5 | OFF / low |
| Buzzer | GPIO7 | OFF / low |
| Fan PWM adapter gate | GPIO6 | low |

`CURRENT_DOUT` is not configured as an active input source at safe boot. Current
sensing must use `CURRENT_ADC_NODE` until the digital-output workaround is
installed and verified.

## External-Signal Findings

The following Rev.1 electrical risks are now documented and represented in
firmware capability flags:

| Area | Rev.1 rule |
| --- | --- |
| ZMCT `CURRENT_DOUT` | Requires voltage-divider cable unless module is proven 3.3 V/open-drain |
| Fan PWM | Requires external open-drain adapter; load is inverted |
| MAX7219 matrix | 5 V modules require non-inverting `74AHCT125`/`74HCT125` buffer |
| TCA9555 external IO | 3.3 V-only, not 5 V tolerant, no raw IO API |
| PMS5003 UART | Must be verified as 3.3 V logic |
| Fan tach | Expects open-collector/open-drain tach output |

## Documents Added Or Updated

- `docs/CURRENT_DOUT_VOLTAGE_DIVIDER_WORKAROUND.md`
- `docs/FAN_PWM_OPEN_DRAIN_WORKAROUND.md`
- `docs/TCA9555_EXTERNAL_IO_SAFETY.md`
- `docs/EXTERNAL_MODULE_BRINGUP_CHECKLIST.md`
- `docs/BOARD_PIN_MAP.md`
- `docs/PROJECT_DECISIONS.md`
- `docs/SAFETY_MODEL.md`
- `docs/API_CONTRACT.md`
- `docs/PROFILE_SCHEMA.md`

## Rev.C Hardware Actions

Rev.C should move the Rev.1 cable/adaptor workarounds onto the PCB:

- ZMCT `CURRENT_DOUT` voltage divider/input protection.
- Fan PWM open-drain/open-collector driver.
- MAX7219 5 V display buffer.
- TCA9555 external IO protection/level handling.
- Stronger protection or documented constraints for PMS UART and fan tach if
  third-party modules are supported.

## Remaining Physical Bring-Up Requirement

This audit cannot replace measurements on real external modules.

Before connecting external modules to the first assembled board:

1. Keep SSR/relay/heater disconnected.
2. Measure external signal voltages relative to AirGuard GND.
3. Confirm every ESP32-S3/TCA9555 input receives no more than 3.3 V.
4. Use the documented fan PWM, ZMCT and matrix adapters where required.
5. Bring up one module at a time.

The first real device build must follow:

```text
docs/FIRST_ASSEMBLY_SEQUENCE.md
docs/EXTERNAL_MODULE_BRINGUP_CHECKLIST.md
```

The following signals must be confirmed one by one before normal operation:

- J4 `FAN_PWM` and `FAN_TACH`.
- J7 `CURRENT_AOUT` and `CURRENT_DOUT`.
- J8 PMS5003 UART/control lines and `FIRE_DIN`; `PMS_TX_SENSOR` must be measured
  before connection and confirmed as 3.3 V logic, not 5 V.
- J9 matrix display through the 5 V buffer.
- J10 touch lines.
- J12 interlock lines.
- J13 `AUX_GPIO`, especially verifying it is not accidentally connected to the
  nearby `+5V` pin.
- J5/J6 OneWire temperature data pins.
