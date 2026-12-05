# CURRENT_DOUT Voltage Divider Workaround

AirGuard 300 Rev.1 routes the external current sensor digital output
`CURRENT_DOUT` directly to ESP32-S3 GPIO2.

Some ZMCT current-sensor modules may drive `DOUT` as a 5 V push-pull logic
signal. ESP32-S3 GPIO pins are not 5 V tolerant, so `CURRENT_DOUT` must not be
used directly unless the external module is confirmed to output 3.3 V logic or
open-drain/open-collector logic pulled up to 3.3 V.

Firmware treats `CURRENT_DOUT` as disabled/untrusted by default. Current sensing
should use `CURRENT_ADC_NODE` unless this workaround is installed and verified.

The cable workaround and the future Rev.C onboard fix are firmware-equivalent:
both are non-inverting voltage dividers/input-protection networks that reduce
possible 5 V logic to ESP32-safe logic.

## Recommended Cable Workaround

Build the voltage divider on the cable between the ZMCT module and the AirGuard
PCB.
Do not modify the PCB for the first prototype unless absolutely necessary.

Use a resistor divider:

```text
ZMCT DOUT ----[ 10k ]---- point A ---- AirGuard CURRENT_DOUT / GPIO2
                              |
                            [ 18k ]
                              |
ZMCT GND ----------------------'------ AirGuard GND
```

`point A` is the protected signal that goes into the AirGuard PCB.

With a 5 V `DOUT` signal:

```text
5 V * 18k / (10k + 18k) = 3.21 V
```

This is suitable for ESP32-S3 GPIO input.

## Parts

- 1x 10k resistor for the series resistor from ZMCT `DOUT`.
- 1x 18k resistor from `point A` to GND.
- Heat-shrink tubing or other proper insulation.
- Multimeter.

## Assembly Steps

1. Identify the ZMCT cable wires: `VCC`, `GND`, analog output, and `DOUT`.
2. Cut only the `DOUT` wire.
3. Solder a 10k resistor in series with `DOUT`, on the path from the ZMCT module
   toward the AirGuard PCB.
4. The output side of that 10k resistor is `point A`.
5. Connect `point A` to the AirGuard PCB `CURRENT_DOUT` input.
6. Solder an 18k resistor from `point A` to the same GND wire that goes to the
   AirGuard PCB.
7. Insulate all exposed resistor leads and solder joints.
8. Before connecting to the ESP32 firmware as an active input, measure the
   voltage from `point A` to GND while the ZMCT `DOUT` output is high.
9. The measured voltage should be approximately 3.2 V. It must not be
   near 5 V.

## Firmware Rule

Do not enable `CURRENT_DOUT` in firmware until the cable workaround is installed
and measured, or until the exact ZMCT module is proven to output safe 3.3 V logic.

For Rev.1 bring-up, the safe default is:

- `CURRENT_ADC_NODE`: enabled for current sensing.
- `CURRENT_DOUT`: disabled and ignored.

Firmware hardware flags:

- `AIRGUARD_CAP_CURRENT_DOUT_REQUIRES_VOLTAGE_DIVIDER = 1`
- `AIRGUARD_CAP_CURRENT_DOUT_INVERTED_WITH_DIVIDER = 0`
- `AIRGUARD_CAP_CURRENT_DOUT_TRUSTED = 0` until the installed module and voltage
  divider are verified.

## Required Future PCB Fix

In the next major AirGuard PCB revision, planned as Rev.C, this cable workaround
should be moved onto the PCB.

The `CURRENT_DOUT` input should include an onboard voltage-divider/input-
protection network equivalent to the cable divider:

- 10k series resistor from the external ZMCT `DOUT` input.
- 18k resistor from the protected ESP32-side node to GND.
- The protected node then connects to ESP32-S3 GPIO2, or to whatever GPIO replaces
  `CURRENT_DOUT` in that revision.

The goal is that future users can connect the ZMCT module directly without
building a separate adapter cable, while still protecting the ESP32 from possible
5 V digital outputs.
