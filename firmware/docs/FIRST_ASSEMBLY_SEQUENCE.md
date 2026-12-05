# AirGuard 300 Rev.1 First Assembly Sequence

This is the mandatory first-build sequence for the first real AirGuard 300 Rev.1
device.

Do not connect all modules at once. Bring up one cable and one module at a time.

Stop immediately if a measured signal is above 3.3 V on any line that reaches
ESP32-S3 or TCA9555.

## Required Tools

- Multimeter.
- Current-limited bench supply if available.
- USB cable for ESP32 logs.
- Known-good 12 V supply.
- Dummy/safe load for relay/SSR tests.
- Printed or open copy of this sequence.

## Stage 0 - Do Not Connect Yet

Before first power:

- Do not connect heater.
- Do not connect SSR load.
- Do not connect relay load.
- Do not connect fan.
- Do not connect ZMCT module.
- Do not connect PMS5003.
- Do not connect MAX7219 matrix.
- Do not connect touch/interlock/AUX cables.

The first boot is the bare AirGuard PCB only.

## Stage 1 - Bare PCB Power Check

Cable/module:

- AirGuard PCB only.
- 12 V supply to J1.

Measurements before ESP32 work:

| Point | Expected |
| --- | --- |
| J1 `+12V` to GND | about 12 V |
| Board `+5V` to GND | about 5 V |
| Board `+3V3` to GND | about 3.3 V |
| J14 `+12V` to GND | about 12 V |
| USB shield/GND to board GND | continuity |

Pass condition:

- Rails are correct.
- No overheating.
- No visible/smell issue.

Only then connect USB and check ESP32 boot logs.

## Stage 2 - Firmware Safe Boot Check

Cable/module:

- AirGuard PCB.
- USB cable.
- No external modules.
- No heater/SSR/relay load.

Expected firmware behavior:

- ESP32 boots.
- Firmware prints board map and capability flags.
- SSR output remains OFF.
- Relay/heater enable remains OFF.
- Buzzer remains OFF except future explicit test pattern.
- Fan PWM adapter gate remains low.
- `CURRENT_DOUT` is not used.

Pass condition:

- No high-risk output activates automatically.

## Stage 3 - Temperature Sensors J5/J6

Cable/module:

- J5 chamber DS18B20 cable.
- J6 outlet DS18B20 cable.

Before connecting:

| Cable pin/signal | Measurement |
| --- | --- |
| Sensor VCC | confirm it is wired to AirGuard `+3V3`, not 5 V |
| Sensor GND | continuity to AirGuard GND |
| Sensor DATA | must not be externally driven to 5 V |

Connect order:

1. Connect J5 only.
2. Boot and confirm chamber sensor is detected.
3. Power off.
4. Connect J6.
5. Boot and confirm outlet sensor is detected.

Pass condition:

- Both sensors read plausible temperature.
- Data line never receives 5 V.

## Stage 4 - ZMCT Current Sensor J7

Cable/module:

- J7 ZMCT current sensor cable.
- `CURRENT_AOUT`.
- Optional `CURRENT_DOUT` through voltage-divider workaround only.

Before connecting:

1. Power the ZMCT module as it will be used.
2. Tie module GND to AirGuard GND for measurement reference.
3. Measure module `AOUT` relative to GND.
4. Measure module `DOUT` relative to GND.

Expected:

| Signal | Allowed |
| --- | --- |
| `CURRENT_AOUT` | analog signal within ESP32 ADC-safe range after board divider/filter |
| `CURRENT_DOUT` direct | not allowed unless proven 3.3 V/open-drain |
| `CURRENT_DOUT` with workaround | about 3.21 V max from a 5 V module output |

Connect order:

1. Connect `+5V`, GND and `CURRENT_AOUT`.
2. Leave `CURRENT_DOUT` disconnected unless the voltage-divider cable is built.
3. If using `CURRENT_DOUT`, connect it only through the documented divider.

Pass condition:

- Current analog reading is stable enough for bring-up.
- `CURRENT_DOUT` never reaches ESP32 GPIO2 above 3.3 V.

See `docs/CURRENT_DOUT_VOLTAGE_DIVIDER_WORKAROUND.md`.

## Stage 5 - PMS5003 / FireGuard J8

Cable/module:

- J8 PMS5003 cable.
- Optional `FIRE_DIN` source.

Before connecting PMS5003 to AirGuard:

1. Power the PMS5003 module from its intended 5 V supply.
2. Tie PMS GND to AirGuard GND for measurement reference.
3. Measure `PMS_TX_SENSOR` relative to GND.

Required measurement:

| Signal | Required |
| --- | --- |
| `PMS_TX_SENSOR` | 3.3 V logic, not 5 V |

Do not connect `PMS_TX_SENSOR` if it measures near 5 V or is unknown.

For control lines:

| Signal | Rule |
| --- | --- |
| `PMS_RX_SENSOR` | AirGuard drives 3.3 V logic through series resistor |
| `PMS_SET` | AirGuard drives 3.3 V logic through series resistor |
| `PMS_RESET` | AirGuard drives 3.3 V logic through series resistor |
| `FIRE_DIN` | TCA9555 3.3 V-only input; dry contact/open-drain/3.3 V only |

Connect order:

1. Connect PMS GND and `+5V`.
2. Confirm PMS powers normally.
3. Connect `PMS_TX_SENSOR` only after the 3.3 V measurement passes.
4. Connect `PMS_RX_SENSOR`, `PMS_SET`, `PMS_RESET`.
5. Connect `FIRE_DIN` only after confirming it cannot be driven to 5 V.

Pass condition:

- PMS UART works.
- `PMS_TX_SENSOR` is confirmed 3.3 V logic.
- `FIRE_DIN` is not exposed to 5 V.

## Stage 6 - MAX7219 Matrix J9

Cable/module:

- J9 matrix display cable.
- External `74AHCT125` or `74HCT125` non-inverting buffer.

Before connecting:

1. Build the display buffer cable.
2. Power buffer VCC from 5 V.
3. Common GND between AirGuard, buffer and MAX7219.
4. Confirm unused buffer input is tied to a defined level.
5. Confirm AirGuard ESP32 signals drive buffer inputs only, not the MAX7219
   module directly.

Signals through buffer:

| AirGuard side | Buffer | Matrix side |
| --- | --- | --- |
| `DISPLAY_DIN` 3.3 V | non-inverting | MAX7219 `DIN` 5 V logic |
| `DISPLAY_CLK` 3.3 V | non-inverting | MAX7219 `CLK` 5 V logic |
| `DISPLAY_CS` 3.3 V | non-inverting | MAX7219 `CS` 5 V logic |

Connect order:

1. Connect AirGuard to buffer inputs.
2. Connect buffer outputs to MAX7219.
3. Connect 5 V and GND.
4. Run display test.

Pass condition:

- Display works.
- ESP32 pins never connect directly to 5 V MAX7219 inputs.

## Stage 7 - Fan J4

Cable/module:

- J4 fan cable.
- External open-drain fan PWM adapter.

Before connecting:

1. Power fan separately if needed.
2. Measure fan PWM wire relative to GND.
3. Measure fan tach wire relative to GND.

Rules:

| Signal | Rule |
| --- | --- |
| `FAN_PWM` | must go through external open-drain adapter |
| `FAN_TACH` | expected open-collector/open-drain; must not be 5 V push-pull |
| Fan power | 12 V/GND only, verify polarity |

Connect order:

1. Connect fan 12 V and GND.
2. Connect AirGuard `FAN_PWM` only to the NMOS gate network of the adapter.
3. Connect fan PWM wire only to the adapter drain side.
4. Connect `FAN_TACH` only if measured/confirmed open-collector or 3.3 V-safe.
5. Run low-risk fan test.

Pass condition:

- Fan responds to PWM adapter.
- Tach pulses are read, or tach remains disabled if unsafe/unknown.
- No 5 V is applied to ESP32 GPIO6/GPIO15.

See `docs/FAN_PWM_OPEN_DRAIN_WORKAROUND.md`.

## Stage 8 - Front Touch J10

Cable/module:

- J10 front touch/buttons cable.

Before connecting:

| Signal | Rule |
| --- | --- |
| `TOUCH_LEFT` | 3.3 V-only TCA9555 IO |
| `TOUCH_RIGHT` | 3.3 V-only TCA9555 IO |
| `TOUCH_OK` | 3.3 V-only TCA9555 IO |
| `TOUCH_BACK` | 3.3 V-only TCA9555 IO |
| `TOUCH_AUX` | 3.3 V-only TCA9555 IO |

Connect only dry contacts, open-drain/open-collector outputs with 3.3 V pull-up,
or known 3.3 V logic.

Connect order:

1. Verify cable pinout.
2. Confirm no touch signal is connected to 5 V.
3. Connect J10.
4. Test every touch/button input one at a time.

Pass condition:

- Every input changes state correctly.
- No TCA9555 input receives 5 V.

## Stage 9 - Interlocks J12

Cable/module:

- J12 filter/cover/interlock cable.

Before connecting:

| Signal | Rule |
| --- | --- |
| `FILTER_PRESENT` | 3.3 V-only TCA9555 IO |
| `COVER_CLOSED` | 3.3 V-only TCA9555 IO |
| `AUX_INTERLOCK` | 3.3 V-only TCA9555 IO |

Connect order:

1. Verify each switch/sensor is dry contact, open-drain/open-collector, or
   known 3.3 V logic.
2. Confirm no interlock signal is connected to 5 V.
3. Connect J12.
4. Test each interlock state.

Pass condition:

- Firmware sees open/closed states correctly.
- No TCA9555 input receives 5 V.

## Stage 10 - AUX GPIO J13

Cable/module:

- J13 AUX cable.

Important:

J13 has `+5V`, `+3V3`, GND and `AUX_GPIO` on the same connector. `+5V` is only
an auxiliary supply. `AUX_GPIO` is still 3.3 V-only TCA9555 IO.

Before connecting:

1. Verify connector orientation.
2. Verify cable pinout with continuity mode.
3. Confirm `AUX_GPIO` is not shorted or swapped to J13 `+5V`.
4. Confirm the external AUX signal is dry contact, open-drain/open-collector, or
   known 3.3 V logic.

Connect order:

1. Connect GND.
2. Connect required power rail only if needed.
3. Connect `AUX_GPIO` last.
4. Test AUX input/output role only through firmware-defined role, not raw IO.

Pass condition:

- `AUX_GPIO` never sees 5 V.
- Firmware role test behaves as expected.

## Stage 11 - AUX 12 V J14

Cable/module:

- J14 auxiliary 12 V cable.

Before connecting:

| Pin | Expected |
| --- | --- |
| J14 `+12V` | about 12 V |
| J14 GND | continuity to board GND |

Connect order:

1. Verify polarity.
2. Connect only the intended 12 V load.
3. Confirm load current is within connector/trace/supply expectations.

Pass condition:

- Correct polarity.
- No excessive current or heating.

## Stage 12 - SSR / Relay / Heater Path

Cable/module:

- SSR control/load wiring.
- Relay/heater enable wiring.
- Heater or dummy load.

This stage happens last.

Before connecting a real heater:

1. Confirm chamber and outlet temperature sensors work.
2. Confirm fan works or safe cooling strategy is available.
3. Confirm interlocks work.
4. Confirm alarm/buzzer path works.
5. Confirm SSR/relay outputs remain OFF after reboot.
6. Use dummy/safe load first.

Connect order:

1. Connect dummy/safe load.
2. Run firmware time-limited SSR test.
3. Run firmware time-limited relay test.
4. Power cycle and confirm both outputs return OFF.
5. Only then connect the real heater circuit.
6. First real heater test must be low-duration and supervised.

Pass condition:

- SSR/relay never latch on unexpectedly.
- Firmware timeout shuts outputs off.
- Temperature readings and safety lockouts work before any long heating test.

## Stop Conditions

Stop immediately if:

- Any ESP32-S3/TCA9555 signal measures above 3.3 V.
- Any connector pinout does not match the schematic.
- Any rail is wrong.
- Any component heats unexpectedly.
- SSR/relay turns on without explicit firmware command.
- A module behaves differently from its documentation.

Document the issue before continuing.
