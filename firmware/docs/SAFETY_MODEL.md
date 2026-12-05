# AirGuard 300 Firmware Safety Model

AirGuard 300 firmware is designed as a standalone safety, filtration and chamber-control controller for enclosed 3D printers.

The project is configurable, but configuration must never bypass hardware safety. User profiles can tune behavior; they cannot redefine the PCB, raw pins, hard limits, or emergency behavior.

## Safety Principles

1. Hardware mapping is fixed in firmware.
2. Public APIs never expose raw GPIO, raw TCA9555 pins, or direct unrestricted output control.
3. SSR and relay outputs are off after boot, reset, configuration change, watchdog reset, and alarm lockout.
4. High-risk outputs can only be controlled through predefined safe roles.
5. Heating-related roles require a valid chamber temperature sensor.
6. Sensor failure forces safe output states.
7. Configuration is validated before activation and again at boot.
8. Hard limits are compiled into firmware and cannot be changed by user profiles.
9. Manual tests are time-limited and require explicit confirmation.
10. The device must remain safe without Wi-Fi, mobile app, printer API, or cloud connectivity.
11. External module signals are untrusted until voltage and output type are verified.

## Fixed Board Definition

The following items are not user-configurable:

- ESP32-S3 pin map.
- TCA9555 pin map.
- Connector electrical functions.
- Output polarity.
- Physical output type: SSR, relay, fan PWM, UART, I2C, OneWire.
- Boot-safe output states.
- Hard safety limits.
- Emergency shutdown behavior.
- Watchdog behavior.

The user cannot remap `J5` into a relay output, change an SSR pin, drive arbitrary GPIO, or disable safety logic through configuration.

## External Signal Voltage Policy

ESP32-S3 GPIO and TCA9555 IO used by AirGuard 300 Rev.1 are 3.3 V logic unless a
specific protected interface says otherwise.

User-facing external signals must be treated as untrusted:

- `CURRENT_DOUT` requires the documented voltage divider unless the module is
  proven safe.
- `FAN_PWM` requires the external open-drain adapter.
- `DISPLAY_DIN`, `DISPLAY_CLK` and `DISPLAY_CS` require a 5 V logic buffer when
  driving 5 V MAX7219 modules.
- TCA9555 external IO is 3.3 V-only and must not receive 5 V.
- PMS5003 UART and fan tach signals must be verified as 3.3 V/open-drain
  compatible before connection.

Firmware may expose capability flags and checklist status for these items, but
profiles and APIs must not downgrade them into arbitrary user-overridable pins.

## Configurable Scope

Profiles and installation configuration may only describe safe behavior:

- Printer/profile name.
- Installed modules.
- Temperature sensor roles.
- Temperature warning and shutdown thresholds inside allowed ranges.
- Fan mode and safe PWM range.
- Print detection method.
- Output role selected from a firmware-defined allowlist.
- Display and alarm preferences.

## Hard Limits

Initial hard limits for firmware implementation:

| Area | Hard rule |
|---|---|
| Chamber temperature | Emergency hard shutdown at or before 70 C |
| User shutdown threshold | User-configurable maximum 65 C |
| SSR after boot | Always OFF |
| Relay after boot | Always OFF |
| Manual output test | Maximum 3 seconds |
| Heater/SSR guarded role | Requires valid chamber sensor |
| Chamber sensor failure | SSR OFF, relay OFF if safety-related, fan safe mode, alarm lockout |
| Invalid config | Reject config and boot into safe setup mode |
| API control | No raw GPIO or permanent force-on endpoint |

These values can be revised during engineering review, but they must remain firmware-owned, not user-owned.

## Output Roles

Outputs are controlled by roles, not arbitrary scripts.

Allowed SSR roles:

- `disabled`
- `manual_test_only`
- `heater_enable_guarded`
- `air_filter_power_guarded`

Allowed relay roles:

- `disabled`
- `manual_test_only`
- `alarm_output`
- `aux_power_guarded`

Every role is implemented by firmware with its own safety checks.

## Boot Sequence

Required boot sequence:

1. Set SSR, relay, buzzer and other high-risk outputs to OFF.
2. Initialize logging.
3. Load active configuration.
4. Validate configuration.
5. Initialize sensors and drivers.
6. Run self-test checks.
7. Enter `IDLE`, `MONITORING`, or `SAFE_SETUP`.

The firmware must not enter normal operation if the configuration is invalid.

## State Machine

The application should use explicit states:

- `BOOT`
- `SELF_TEST`
- `SAFE_SETUP`
- `IDLE`
- `MONITORING`
- `ACTIVE_FILTERING`
- `GUARDED_HEATING`
- `MANUAL_TEST`
- `ALARM`
- `LOCKOUT`

`ALARM` and `LOCKOUT` states must block SSR and relay activation except for explicitly safe alarm signaling.

## Manual Test Rules

Manual tests must:

- Require explicit confirmation.
- Have a firmware-enforced timeout.
- Return output to OFF automatically.
- Be logged.
- Be blocked when required sensors are missing.

No command may latch SSR or relay ON indefinitely.

## Operation Plans

Heating and filtering are modeled as operation plans.

An operation plan is a validated, time-bounded intent, not raw output control.

Examples:

- Chamber preheat.
- Timed air filtration.
- Post-print ventilation.
- Manual diagnostic cycle.

Every operation plan must define:

- Type.
- Maximum duration.
- Required sensors.
- Output roles it may use.
- Completion conditions.
- Safety shutdown conditions.

Phone/app disconnection does not cancel a valid running plan. Firmware owns execution after validation.

Unexpected ESP32 reboot or power loss cancels high-risk heating plans and returns outputs to safe OFF state unless a future reviewed safety policy explicitly allows resume.

## Configuration Lifecycle

Configuration files:

- `config_active.json`: currently active validated configuration.
- `config_pending.json`: uploaded but not yet activated configuration.
- `config_last_known_good.json`: fallback after failed activation.

Activation sequence:

1. Validate schema.
2. Validate safety rules.
3. Save as pending.
4. Run self-test.
5. Promote to active only if checks pass.
6. Otherwise revert to last known good or safe setup mode.

## API Safety

The API is a request layer, not a hardware control layer.

Allowed:

- Read status.
- Read sensors.
- Read hard limits.
- Validate configuration.
- Apply validated configuration.
- Set fan target within safe range.
- Start time-limited output test.
- Acknowledge alarm.

Forbidden:

- Set raw GPIO.
- Write raw expander pins.
- Disable hard limits.
- Disable sensor-failure shutdown.
- Force SSR or relay on permanently.
- Change board pin mapping.

## Degraded Safe Operation

The device should remain useful when possible:

- PMS5003 missing: continue temperature-based control if enabled.
- Display missing: continue API/serial operation.
- Outlet temperature sensor missing: continue chamber-only operation if configured.
- Chamber temperature sensor missing: disable guarded heating and enter alarm/safe mode.
- Wi-Fi missing: local safety logic continues.

## First Commissioning

High-risk roles should remain disarmed until first commissioning is completed:

1. Confirm board power rails.
2. Confirm chamber sensor.
3. Confirm fan test.
4. Confirm display/alarm behavior.
5. Confirm SSR/relay test without hazardous load.
6. Explicitly arm guarded roles.

This protects first-run users from accidental output activation.

## Buzzer Safety Feedback

Buzzer output should be used for safety-relevant feedback:

- Short setup/boot feedback.
- Repeating warning pattern.
- Distinct critical alarm pattern.
- Lockout pattern requiring user acknowledgement.
- Manual test confirmation pattern.

Critical alarm buzzer behavior should not be silently disabled by ordinary profiles. If quiet operation is supported, visual/API alarm state must remain active and critical physical alerting must still have a reviewed fallback.

Detailed buzzer behavior is defined in `BUZZER_POLICY.md`.

## Liability Boundary

AirGuard 300 firmware can reduce risk through monitoring, validation, lockouts and safe defaults, but it cannot guarantee safety of a user-built electrical or thermal system.

Documentation must state that users are responsible for correct wiring, rated components, fuses, independent thermal protection, safe enclosure design, local regulations and supervised testing.

The firmware safety layer is not a replacement for proper electrical and thermal engineering.
