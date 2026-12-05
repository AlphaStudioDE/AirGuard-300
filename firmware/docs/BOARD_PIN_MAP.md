# AirGuard 300 Rev.1 Board Pin Map

Source: final AirGuard 300 Rev.1 KiCad project v0_77.

This mapping is fixed by the PCB. Printer profiles must not override these pins.

## High-Risk Outputs

| Function | PCB net | ESP32-S3 GPIO | Safe boot state |
| --- | --- | ---: | --- |
| SSR control | `SSR_CTRL` | GPIO4 | OFF / low |
| Heater enable / relay path | `HEATER_ENABLE` | GPIO5 | OFF / low |
| Buzzer | `BUZZER_CTRL` | GPIO7 | OFF / low |
| Fan PWM adapter gate | `FAN_PWM` | GPIO6 | gate low |

## Inputs

| Function | PCB net | ESP32-S3 GPIO |
| --- | --- | ---: |
| Current analog node | `CURRENT_ADC_NODE` | GPIO1 |
| Current digital output | `CURRENT_DOUT` | GPIO2, disabled until verified |
| Chamber temperature one-wire | `TEMP_CHAMBER_GPIO` | GPIO8 |
| Outlet temperature one-wire | `TEMP_OUTLET_GPIO` | GPIO9 |
| Fan tachometer | `FAN_TACH_GPIO` | GPIO15 |
| TCA9555 interrupt | `TCA_INT` | GPIO38 |
| USB VBUS detect | `USB_VBUS_DET` | GPIO39 |

## Buses And Peripherals

| Function | PCB net | ESP32-S3 GPIO |
| --- | --- | ---: |
| Matrix display DIN | `DISPLAY_DIN` | GPIO10 |
| Matrix display CLK | `DISPLAY_CLK` | GPIO11 |
| Matrix display CS | `DISPLAY_CS` | GPIO12 |
| I2C SDA | `I2C_SDA` | GPIO13 |
| I2C SCL | `I2C_SCL` | GPIO14 |
| PMS sensor TX to MCU RX | `PMS_TX_SENSOR_GPIO` | GPIO16 |
| MCU TX to PMS sensor RX | `PMS_RX_GPIO` | GPIO17 |
| PMS SET | `PMS_SET_GPIO` | GPIO18 |
| Native USB D- | `USB_D-` | GPIO19 |
| Native USB D+ | `USB_D+` | GPIO20 |
| PMS reset | `PMS_RESET_GPIO` | GPIO21 |
| UART0 TX | `UART0_TX` | GPIO43 |
| UART0 RX | `UART0_RX` | GPIO44 |
| Boot strap | `BOOT` | GPIO0 |

## Pin Safety Notes

- GPIO0 is a strapping pin and is used only for boot mode control.
- GPIO19 and GPIO20 are reserved for native USB D-/D+.
- GPIO43 and GPIO44 are UART0 service pins.
- GPIO45 and GPIO46 are not used by this PCB.
- GPIO3 is not used by this PCB.
- `CURRENT_DOUT` is treated as untrusted on Rev.1. Some external current-sensor modules may drive this signal at 5 V, which is not safe for ESP32-S3 GPIO. Firmware must use `CURRENT_ADC_NODE` for current sensing unless `CURRENT_DOUT` is reduced through the documented voltage-divider input protection or proven to be 3.3 V/open-drain. See `docs/CURRENT_DOUT_VOLTAGE_DIVIDER_WORKAROUND.md`.
- Rev.1 drives `DISPLAY_DIN`, `DISPLAY_CLK` and `DISPLAY_CS` at 3.3 V. For a 5 V MAX7219 matrix module, use an external non-inverting `74AHCT125`/`74HCT125` buffer on these three lines. Rev.C should move this buffer onto the PCB. Firmware polarity is unchanged.
- Rev.1 routes `FAN_PWM` through only `R_FAN_PWM = 100R` to J4. Some 4-wire fans may pull the PWM wire to 5 V, so do not connect a fan PWM wire blindly. Use the external open-drain adapter. Rev.C should move this adapter onto the PCB. Firmware treats the fan load as inverted. See `docs/FAN_PWM_OPEN_DRAIN_WORKAROUND.md`.
- `FAN_TACH_GPIO` expects an open-collector/open-drain tachometer signal. AirGuard provides a 3.3 V pull-up through the board circuit. Do not connect a fan or adapter that actively drives tach to 5 V.
- PMS5003 is powered from 5 V, but ESP32-S3 UART pins are 3.3 V-only. Use PMS5003-compatible 3.3 V UART logic and verify clone modules before connecting.
- All external TCA9555 IO lines are 3.3 V-only and are not 5 V tolerant. This includes J10 touch inputs, J12 interlocks, J13 `AUX_GPIO` and J8 `FIRE_DIN`. J13 exposes `+5V` as an auxiliary supply only; it is not the logic level for `AUX_GPIO`. See `docs/TCA9555_EXTERNAL_IO_SAFETY.md`.
- Before attaching external modules, follow `docs/EXTERNAL_MODULE_BRINGUP_CHECKLIST.md`.
