# AirGuard 300 Rev.1 v0.74 - connector mating checklist

This checklist is for external cable plugs and AliExpress modules/sensors.
PCBWay BOM covers the PCB-mounted headers. Cable-side mating plugs are usually not included in PCBA assembly.

## PCB-side connector families

| PCB refs | PCB-mounted connector | Cable-side plug needed |
|---|---|---|
| J1, J2, J3, J14 | Phoenix Contact 1755736 / MSTBVA 2,5/2-G-5,08, 2-pin, 5.08 mm | 2-pin female pluggable terminal block, 5.08 mm, compatible with MSTB 2,5/2-ST-5,08 / 1757019 or equivalent |
| J4, J7, J13 | JST XH vertical header, 4-pin, 2.50 mm | JST-XH 4-pin housing/cable, XHP-4 or ready-made JST-XH 4P cable |
| J5, J6 | JST XH vertical header, 3-pin, 2.50 mm | JST-XH 3-pin housing/cable, XHP-3 or ready-made JST-XH 3P cable |
| J8, J10 | JST XH vertical header, 7-pin, 2.50 mm | JST-XH 7-pin housing/cable, XHP-7 or ready-made JST-XH 7P cable |
| J9, J12 | JST XH vertical header, 5-pin, 2.50 mm | JST-XH 5-pin housing/cable, XHP-5 or ready-made JST-XH 5P cable |

## Connector-by-connector check

| Ref | Function | PCB pins / nets | PCB connector | Required cable-side plug | AliExpress/module check |
|---|---|---|---|---|---|
| J1 | 12V_IN | 1: +12V, 2: GND | 2-pin 5.08 mm pluggable terminal header | 2-pin female 5.08 mm pluggable terminal plug | Power supply cable likely bare wires. Fit to screw plug manually. |
| J14 | AUX_12V | 1: +12V, 2: GND | 2-pin 5.08 mm pluggable terminal header | 2-pin female 5.08 mm pluggable terminal plug | Any auxiliary 12V load/supply cable likely bare wires. Fit to screw plug manually. |
| J2 | SSR_CTRL | 1: SSR_IN_MINUS, 2: GND | 2-pin 5.08 mm pluggable terminal header | 2-pin female 5.08 mm pluggable terminal plug | Check SSR/control module cable. If bare wires, OK. If JST/Dupont, replace/adapter needed. |
| J3 | RELAY_COIL | 1: +12V, 2: RELAY_COIL_MINUS | 2-pin 5.08 mm pluggable terminal header | 2-pin female 5.08 mm pluggable terminal plug | Check relay coil cable. If bare wires, OK. If fixed plug, replace/adapter needed. |
| J5 | DS18B20 chamber | 1: +3V3, 2: TEMP_CHAMBER_DATA, 3: GND | JST-XH 3P, 2.50 mm | JST-XH 3P cable/housing | DS18B20 probes often have bare red/yellow/black wires or Dupont. Need JST-XH 3P termination. |
| J6 | DS18B20 outlet | 1: +3V3, 2: TEMP_OUTLET_DATA, 3: GND | JST-XH 3P, 2.50 mm | JST-XH 3P cable/housing | Same as J5. Verify wire colors before plugging in. |
| J4 | BLOWER 4P | 1: +12V, 2: GND, 3: FAN_PWM_J4, 4: FAN_TACH_J4 | JST-XH 4P, 2.50 mm | JST-XH 4P cable/housing | Check fan/blower connector. Many fans use JST-PH, JST-XH, Dupont, or bare wires. Pin order must be verified. |
| J7 | ZMCT103C module | 1: +5V, 2: GND, 3: CURRENT_AOUT, 4: CURRENT_DOUT | JST-XH 4P, 2.50 mm | JST-XH 4P cable/housing | Many ZMCT modules use screw terminal + pin header/Dupont. Likely adapter cable needed. Verify AO/DO/VCC/GND order. |
| J8 | PMS5003 FireGuard | 1: +5V, 2: GND, 3: PMS_TX_SENSOR, 4: PMS_RX_TO_SENSOR, 5: PMS_SET_IN, 6: PMS_RESET_IN, 7: NC/extra depending module wiring | JST-XH 7P, 2.50 mm | JST-XH 7P cable/housing | PMS5003 often uses small 8-pin/1.25 mm cable, not JST-XH. Very likely adapter cable needed. Verify exact PMS cable pinout. |
| J9 | MAX7219 display | 1: +5V, 2: GND, 3: DISPLAY_DIN_J9, 4: DISPLAY_CS_J9, 5: DISPLAY_CLK_J9 | JST-XH 5P, 2.50 mm | JST-XH 5P cable/housing | MAX7219 matrix modules often use Dupont-style 2.54 mm header. Likely Dupont-to-JST-XH adapter needed. |
| J10 | FRONT_TOUCH | 1-7: front panel/touch lines | JST-XH 7P, 2.50 mm | JST-XH 7P cable/housing | Must verify actual front panel/touch module connector and pin order. |
| J12 | INTERLOCKS | 1-5: interlock inputs/related lines | JST-XH 5P, 2.50 mm | JST-XH 5P cable/housing | Switch/interlock wiring likely bare wires. Terminate into JST-XH 5P or adapter. |
| J13 | AUX_GPIO | 1-4: auxiliary GPIO lines | JST-XH 4P, 2.50 mm | JST-XH 4P cable/housing | Depends on future accessory. Terminate/adapt to JST-XH 4P. |

## Minimum parts to buy separately if not included

- 2-pin 5.08 mm female pluggable terminal plugs: at least 4 pcs for J1/J2/J3/J14; buy extra.
- JST-XH 3P cables/housings: at least 2 pcs for J5/J6; buy extra.
- JST-XH 4P cables/housings: at least 3 pcs for J4/J7/J13; buy extra.
- JST-XH 5P cables/housings: at least 2 pcs for J9/J12; buy extra.
- JST-XH 7P cables/housings: at least 2 pcs for J8/J10; buy extra.

Recommended AliExpress search terms:

- `JST XH 2.5mm connector kit`
- `JST XH 3 pin cable 2.5mm`
- `JST XH 4 pin cable 2.5mm`
- `JST XH 5 pin cable 2.5mm`
- `JST XH 7 pin cable 2.5mm`
- `5.08mm pluggable terminal block 2 pin female plug`
- `KF2EDG 5.08 2P plug`

## Important rule before powering

Do not trust wire colors or AliExpress listing photos. Check continuity and pin order with a multimeter before connecting the first assembled PCB.
