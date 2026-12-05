# External Module Bring-Up Checklist

Use this checklist before connecting external modules to AirGuard 300 Rev.1.

The rule is simple: never assume an external cable signal is safe for ESP32-S3
or TCA9555 until its voltage and output type are known.

For the first real device build, follow the full ordered procedure first:

```text
docs/FIRST_ASSEMBLY_SEQUENCE.md
```

## General Checks

1. Confirm AirGuard GND and module GND are common where required.
2. Measure every signal line before connecting it to AirGuard.
3. Confirm no ESP32-S3 or TCA9555 input receives more than 3.3 V.
4. Confirm external outputs are open-drain/open-collector or 3.3 V push-pull.
5. Keep SSR/relay/heater disconnected during first signal bring-up.

## First Assembly Mandatory Confirmation

During the first real AirGuard 300 Rev.1 assembly, every external connector and
module must be confirmed one by one before normal operation.

Do not connect all modules at once.

Required first-assembly order:

1. Follow `docs/FIRST_ASSEMBLY_SEQUENCE.md`.
2. Power the bare AirGuard PCB only.
3. Confirm `+12V`, `+5V`, `+3V3` and GND rails with a meter.
4. Confirm ESP32 boots with SSR, relay and heater wiring disconnected.
5. Connect and test one external module at a time.
6. Before plugging a module into AirGuard, power that module separately if
   needed and measure its signal pins relative to AirGuard GND.
7. Record whether every module signal is 3.3 V logic, open-drain/open-collector,
   dry contact, or unsafe/unknown.
8. If any signal can reach 5 V, do not connect it directly to ESP32-S3 or
   TCA9555-related pins.
9. Only after all low-voltage modules are verified, continue to SSR/relay/heater
   tests with a dummy/safe load and firmware-enforced timeout.

Signals that must be explicitly confirmed during first assembly:

| Connector | Signal(s) to confirm |
| --- | --- |
| J4 fan | `FAN_PWM`, `FAN_TACH` |
| J7 ZMCT | `CURRENT_AOUT`, `CURRENT_DOUT` |
| J8 PMS5003 / FireGuard | `PMS_TX_SENSOR`, `PMS_RX_SENSOR`, `PMS_SET`, `PMS_RESET`, `FIRE_DIN` |
| J9 matrix | `DISPLAY_DIN`, `DISPLAY_CLK`, `DISPLAY_CS` through the buffer |
| J10 front touch | all touch lines |
| J12 interlocks | `FILTER_PRESENT`, `COVER_CLOSED`, `AUX_INTERLOCK` |
| J13 AUX | `AUX_GPIO`; verify it is not accidentally connected to the nearby `+5V` pin |
| J5/J6 temperature | OneWire data pins with 3.3 V sensors only |

## J4 Fan

- `FAN_PWM` must use the documented external open-drain adapter.
- Do not connect a fan PWM wire directly to AirGuard `FAN_PWM`.
- `FAN_TACH` expects an open-collector/open-drain tach output. AirGuard provides
  a 3.3 V pull-up.
- If the tach wire is actively driven to 5 V by the fan or adapter, do not
  connect it directly.

See `docs/FAN_PWM_OPEN_DRAIN_WORKAROUND.md`.

## J7 ZMCT Current Sensor

- `CURRENT_AOUT` is the preferred current-sensing input.
- `CURRENT_DOUT` is untrusted on Rev.1.
- If the module `DOUT` signal is used, reduce it through the documented
  voltage-divider cable before connecting it to AirGuard.

See `docs/CURRENT_DOUT_VOLTAGE_DIVIDER_WORKAROUND.md`.

## J8 PMS5003 / Fire Input

- PMS5003 is powered from 5 V, but AirGuard UART GPIO is 3.3 V logic.
- Before connecting `PMS_TX_SENSOR` to AirGuard/ESP32, power the PMS5003 module
  and measure its TX output relative to AirGuard GND. It must be 3.3 V logic,
  not 5 V.
- If `PMS_TX_SENSOR` measures near 5 V or the output level is unknown, do not
  connect it directly to AirGuard.
- `PMS_RX_SENSOR`, `PMS_SET` and `PMS_RESET` also remain ESP32-side 3.3 V logic
  control signals through series resistors; do not attach them to an external
  5 V push-pull driver.
- `FIRE_DIN` is a TCA9555-side 3.3 V input. Use dry contact, open-drain, or
  known 3.3 V logic only.

## J9 Matrix Display

- If the MAX7219 module is powered from 5 V, use a non-inverting
  `74AHCT125`/`74HCT125` buffer for `DIN`, `CLK` and `CS`.
- The buffer does not change firmware polarity.

## J10, J12 And J13 TCA9555 IO

- All TCA9555 external IO lines are 3.3 V-only.
- J13 `+5V` is an auxiliary supply only; it is not the logic level for
  `AUX_GPIO`.
- Do not connect 5 V logic to touch, interlock, fire or AUX GPIO lines.

See `docs/TCA9555_EXTERNAL_IO_SAFETY.md`.

## J5 And J6 DS18B20

- Use 3.3 V DS18B20 wiring from AirGuard.
- Do not attach 5 V OneWire modules to the data pins.

## J1 And J14 Power

- J1 and J14 carry 12 V power and GND.
- Verify polarity with a meter before connecting loads.
- These connectors are not logic connectors.
