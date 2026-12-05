# FAN_PWM Open-Drain Workaround

AirGuard 300 Rev.1 routes ESP32-S3 `FAN_PWM` to connector J4 through
`R_FAN_PWM = 100R`.

Many 4-wire PWM fans use an internal pull-up on the PWM control pin. Depending
on the fan, this pull-up may be to 5 V. ESP32-S3 GPIO pins are not 5 V tolerant,
so the fan PWM wire must not be connected blindly until the fan input behavior
is verified.

This is mainly a risk for 4-wire fans with a dedicated PWM control wire. A simple
2-wire fan, or a setup where the PWM wire is not connected, does not expose this
specific GPIO risk.

## Rev.1 Safe Bring-Up Rule

For the first hardware bring-up:

- Do not connect the fan PWM wire directly to AirGuard J4 `FAN_PWM`.
- Power and ground may be checked separately.
- Tachometer may be checked separately if the tach output level is verified.
- Measure the fan PWM wire relative to GND before connecting it to the ESP32-side
  signal.

If the fan PWM wire sits near 5 V when the fan is powered and not driven, do not
connect it directly to J4 `FAN_PWM`.

## Recommended Cable Adapter

Use an external open-drain/open-collector style adapter on the fan cable.

Recommended simple NMOS version:

```text
AirGuard J4 FAN_PWM ----[ 1k ]---- gate  small NMOS
                                   |
                                [100k]
                                   |
                                  GND

Fan PWM wire -------------------- drain
source -------------------------- GND

Fan GND and AirGuard GND must be common.
```

Suitable small MOSFET examples: `2N7002`, `BSS138`, or similar small-signal
logic-level NMOS.

Important: the fan PWM wire must go to the NMOS drain, not directly to the
AirGuard J4 `FAN_PWM` pin. The AirGuard J4 `FAN_PWM` pin drives only the NMOS
gate through the 1k resistor.

This adapter inverts the control signal:

- ESP32 GPIO high -> NMOS on -> fan PWM line low.
- ESP32 GPIO low -> NMOS off -> fan internal pull-up drives PWM line high.

Firmware must use an inverted PWM mode if this adapter is installed.

## Firmware Rule

Rev.1 firmware must not perform aggressive fan PWM tests by default. Fan PWM
support should remain disabled or test-limited until the fan PWM input level and
adapter wiring are confirmed.

Recommended initial test frequency for 4-wire fan PWM, after electrical safety
is confirmed: 25 kHz.

Rev.1 firmware assumes this cable adapter for controlled 4-wire fan PWM use:

- `AIRGUARD_CAP_FAN_PWM_REQUIRES_EXTERNAL_OPEN_DRAIN_ADAPTER = 1`
- `AIRGUARD_CAP_FAN_PWM_INVERTED_WITH_ADAPTER = 1`
- `AIRGUARD_CAP_FAN_PWM_DEFAULT_TEST_HZ = 25000`

When the adapter is installed, the electrical output at the fan PWM wire is
inverted compared with the ESP32 GPIO gate drive.

## Required Future PCB Fix

Rev.C should replace the direct push-pull `FAN_PWM` connection with an onboard
open-drain/open-collector compatible driver for 4-wire fan PWM control.

The preferred Rev.C behavior:

- ESP32 drives only a transistor/buffer input.
- Fan PWM line is never directly connected to ESP32 GPIO.
- Driver supports fan-side pull-up to 5 V.
- Firmware clearly marks whether the fan PWM path is inverted.
- Keep the existing safety default: fan PWM disabled during boot until firmware
  intentionally starts fan control.
- This Rev.C onboard circuit should replace the Rev.1 cable adapter.
