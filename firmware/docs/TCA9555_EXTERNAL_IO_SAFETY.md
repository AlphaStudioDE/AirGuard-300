# TCA9555 External IO Safety

AirGuard 300 Rev.1 uses a TCA9555 IO expander powered from `+3V3`.

All TCA9555-connected external IO lines are 3.3 V logic only. They are not
5 V tolerant.

## Affected Connectors

The following connector signals must be treated as 3.3 V-only logic:

| Connector | Signals |
| --- | --- |
| J10 `FRONT_TOUCH` | `TOUCH_LEFT`, `TOUCH_RIGHT`, `TOUCH_OK`, `TOUCH_BACK`, `TOUCH_AUX` |
| J12 `INTERLOCKS` | `FILTER_PRESENT`, `COVER_CLOSED`, `AUX_INTERLOCK` |
| J13 `AUX_GPIO` | `AUX_GPIO` |
| J8 `PMS5003/FIRE` | `FIRE_DIN` |

J13 also exposes `+5V`, but that does not make `AUX_GPIO` a 5 V signal. The
`+5V` pin is only an auxiliary supply rail. `AUX_GPIO` remains connected to the
3.3 V TCA9555 domain.

## Allowed Rev.1 Wiring

Allowed external connections:

- Dry contact to GND.
- Open-drain/open-collector output with pull-up to `+3V3`.
- 3.3 V push-pull output, only when the source is known and tested.

Not allowed:

- 5 V push-pull signal.
- Pull-up to 5 V on any TCA9555 IO line.
- External module output with unknown voltage.
- Direct connection to printer control-board IO unless its voltage and output
  type are verified.

## Firmware Policy

Firmware must treat TCA9555 user-facing IO as protected roles, not raw pins.

Required behavior:

- Do not expose raw TCA9555 pin writes through REST, WebSocket, serial commands
  or profile files.
- Initialize unassigned external TCA9555 pins as inputs/high impedance.
- Keep interlocks and touch inputs role-based.
- Reject profiles that try to use TCA9555 lines as arbitrary GPIO.
- Document every official profile with expected wiring type and voltage.

Capability flags:

- `AIRGUARD_CAP_TCA9555_EXTERNAL_IO_3V3_ONLY = 1`
- `AIRGUARD_CAP_TCA9555_EXTERNAL_IO_5V_TOLERANT = 0`
- `AIRGUARD_CAP_TCA9555_DEFAULT_INPUTS_ONLY = 1`
- `AIRGUARD_CAP_TCA9555_RAW_IO_ALLOWED = 0`

## Bring-Up Check

Before connecting any external TCA9555-related cable:

1. Power the external module separately if required.
2. Measure the signal voltage relative to AirGuard GND.
3. Confirm the signal never exceeds 3.3 V.
4. Confirm the output type is dry contact, open-drain/open-collector, or known
   3.3 V logic.
5. Only then connect it to the AirGuard PCB.

## Rev.C Requirement

Rev.C should add onboard protection for user-facing TCA9555 IO:

- Series resistors on external IO lines.
- ESD/input protection suitable for cabled signals.
- Clear separation between `+5V` supply pins and 3.3 V logic pins.
- Level shifting or dedicated protected inputs wherever 5 V accessories are
  expected.

`AUX_GPIO` is the highest-risk Rev.1 TCA9555 external IO because J13 exposes
`+5V`, `+3V3`, GND and `AUX_GPIO` on the same connector.
