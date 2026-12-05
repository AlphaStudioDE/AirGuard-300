# AirGuard 300 Project Decisions

## Product Name

Firmware and public project name:

```text
AirGuard 300
```

Historical/internal names such as SnapHeater may appear in old hardware folders, but public firmware and documentation should use AirGuard 300.

## Product Positioning

Primary description:

```text
AirGuard 300: open safety, air-quality and chamber-control firmware for enclosed 3D printers.
```

Primary tagline:

```text
AirGuard 300 - built to be the safest open chamber-heating controller for enclosed 3D printers.
```

Additional approved positioning lines:

```text
Safety-first open firmware for chamber heating, filtration and air monitoring.
Safety-first chamber control for enclosed 3D printers.
Open firmware for safer chamber heating, filtration and air monitoring.
Designed around safety, not added safety as an afterthought.
Chamber heating with guardrails.
Safety-first by design.
Built to make chamber heating safer, observable and configurable.
```

Marketing direction:

```text
Do not simply claim "we are the best".
Build the whole project language around safety-first engineering until users naturally associate AirGuard 300 with the safest open chamber-control approach.
```

Avoid unsupported absolute claims in technical/legal documentation, but keep confident safety-first product positioning in public-facing copy.


## User Interface Levels

The user interface should provide three modes:

- `Basic`: guided setup, safe defaults, official profiles, no risky details.
- `Advanced`: thresholds, module presence, fan strategy, integration options.
- `Developer`: API, logs, diagnostics, support bundle, profile import/export.

No mode exposes raw GPIO control, hard-limit editing or permanent force-on commands for SSR/relay.

## UI Languages

Default language:

```text
English
```

Initial supported languages:

- English
- Polish
- German

Additional target languages if storage and maintenance remain manageable:

- Spanish
- French
- Italian

Translations should live as separate resource files so firmware logic is not duplicated per language.

Low-quality or machine-only translations should not block firmware development. Safety-critical text must be reviewed carefully.

## Support Bundle

Firmware should expose a support bundle endpoint/file containing:

- Firmware version.
- Board revision.
- API version.
- Active profile/config.
- Capabilities.
- Hard limits.
- Sensor status.
- Recent event log.
- Last alarms and lockout reasons.

The support bundle must not expose Wi-Fi passwords or other secrets.

## Factory Diagnostic

The first firmware target should be a safe factory/bring-up diagnostic mode:

- All high-risk outputs OFF after boot.
- Serial log over USB.
- Board capability printout.
- I2C/TCA9555 probe.
- Sensor tests.
- Display test.
- Fan test.
- SSR/relay tests only with explicit confirmation and firmware-enforced timeout.

## Profile Versioning

Every profile must include:

```json
{
  "schema_version": 1,
  "profile_version": "1.0.0",
  "min_firmware": "0.1.0"
}
```

Firmware must reject unsupported schema versions.

## Firmware License

Preferred firmware license:

```text
Apache License 2.0
```

Reason:

- It is open source.
- It allows users and companies to use, modify and redistribute the firmware.
- It requires preserving copyright/license notices.
- It includes an explicit patent grant.
- A `NOTICE` file can be used to preserve attribution to the original AirGuard 300 project.

This is not legal advice; final licensing should be reviewed before public release.

## Integrations

Planned integration-friendly architecture:

- Local REST API.
- WebSocket live events.
- MQTT later.
- Home Assistant discovery later.
- Klipper/Moonraker later.
- OctoPrint later.

Integrations must never bypass SafetyController.

## ESP-IDF Partition Strategy

Firmware should use OTA-capable partitioning:

- Factory or recovery app.
- OTA slot A.
- OTA slot B.
- NVS for credentials and small persistent state.
- Filesystem partition for web UI, profile templates and static assets.
- Optional event log storage.

OTA update must support rollback or recovery when the new image fails self-test.

## Runtime Command Persistence

Phone/app disconnection must not cancel a valid running operation.

If a user starts a time-limited guarded operation, firmware should store a safe operation plan:

- Operation type.
- Start timestamp/monotonic start time.
- Duration.
- Safety limits active at start.
- Required sensors/modules.
- Expiry condition.

If the phone disconnects, the operation continues under firmware control until completion or safety shutdown.

After completion, the active operation record is cleared.

On ESP32 reboot or power loss during high-risk heating, firmware should default to OFF and require explicit re-arming unless a future reviewed policy says otherwise. A disconnected phone is acceptable; an unexpected reboot is not the same safety case.

## Operation Plan Engine

AirGuard 300 treats heating, filtering and ventilation cycles as first-class operation plans, not as direct output toggles.

Example operation:

```json
{
  "type": "chamber_preheat",
  "target_c": 45,
  "max_duration_min": 120,
  "postrun_fan_min": 10
}
```

The phone, web UI, serial console or external app may request an operation plan. Firmware validates it, stores it, and the SafetyController executes it under hard limits.

Direct commands such as "SSR on forever" are not part of the product model.

## Accepted Firmware Architecture Ideas

The following concepts are accepted for the firmware roadmap:

- Operation Plan Engine.
- Safety score for profile/config creator.
- Preflight checklist before heating or high-risk operations.
- Dry-run/simulation mode.
- Event-driven core.
- Command queue.
- Central safety/policy engine.
- Device friendly name plus stable technical ID.
- Local-only privacy model.
- Firmware build channels: factory-diagnostic, beta, stable.
- Recovery mode.
- Alarm taxonomy with explicit error codes.
- Startup self-test.
- Hardware revision abstraction.
- Profiles as packages with docs and wiring notes.

These concepts must preserve the safety model: user interfaces request actions, firmware validates and decides.

## Required Future Hardware Fixes

AirGuard 300 Rev.1 treats `CURRENT_DOUT` from the external ZMCT current-sensor
module as untrusted because some modules may output 5 V logic. Rev.1 firmware
must ignore this signal by default and use `CURRENT_ADC_NODE` for current sensing.

The next major PCB revision, planned as Rev.C, must add an onboard voltage
divider/input-protection network for `CURRENT_DOUT` so users do not need to build
an adapter cable. The intended simple fix is equivalent to the Rev.1 cable
workaround:

- 10k series resistor from external ZMCT `DOUT`.
- 18k resistor from the protected ESP32-side node to GND.
- Protected node connected to the ESP32 digital input.

See `docs/CURRENT_DOUT_VOLTAGE_DIVIDER_WORKAROUND.md`.

AirGuard 300 Rev.1 drives the external MAX7219 matrix display lines directly
from ESP32-S3 3.3 V GPIO. Many MAX7219 modules are powered from 5 V, so 3.3 V
logic may work but can be marginal.

Rev.C should add one onboard non-inverting 5 V logic buffer for the display
signals. Preferred part family:

- `74AHCT125`, with `74HCT125` as an acceptable fallback.

Required buffered lines:

- `DISPLAY_DIN`
- `DISPLAY_CLK`
- `DISPLAY_CS`

The buffer should be powered from 5 V, with common GND. The ESP32-side inputs
receive 3.3 V logic, and the MAX7219-side outputs provide 5 V logic. The fourth
unused buffer channel must have its input tied to a defined logic level and must
not be left floating. Add a 100 nF decoupling capacitor close to the buffer IC.
This buffer is non-inverting, so firmware should use the same MAX7219 signal
polarity whether the buffer is external on the Rev.1 cable or onboard in Rev.C.
Firmware should still expose the hardware capability flags:
`AIRGUARD_CAP_MATRIX_DISPLAY_REQUIRES_5V_BUFFER = 1` and
`AIRGUARD_CAP_MATRIX_DISPLAY_BUFFER_INVERTS = 0`.

AirGuard 300 Rev.1 also routes `FAN_PWM` from ESP32-S3 to J4 through only
`R_FAN_PWM = 100R`. Some 4-wire PWM fans may pull their PWM control wire to 5 V,
which should not be directly applied to ESP32 GPIO.

Rev.1 firmware assumes that controlled 4-wire fan PWM uses the external cable
adapter described in `docs/FAN_PWM_OPEN_DRAIN_WORKAROUND.md`. Therefore Rev.1
firmware must treat fan PWM as adapter-required and inverted at the fan load.
The same firmware behavior remains valid when the adapter is moved onto the
Rev.C PCB.

Rev.C should add an onboard open-drain/open-collector compatible fan PWM driver:

- Fan PWM line must not connect directly to ESP32 GPIO.
- Driver must tolerate fan-side pull-up to 5 V.
- Firmware must know whether the driver inverts the PWM signal.
- Safe boot remains fan PWM disabled/off until firmware starts a guarded test or
  operation.

See `docs/FAN_PWM_OPEN_DRAIN_WORKAROUND.md`.

AirGuard 300 Rev.1 exposes several TCA9555-connected signals on external
connectors. The TCA9555 is powered from `+3V3`, so these IO lines are 3.3 V-only
and are not 5 V tolerant:

- J10 touch inputs.
- J12 interlock inputs.
- J13 `AUX_GPIO`.
- J8 `FIRE_DIN`.

J13 is especially easy to misuse because it also exposes `+5V`; this is an
auxiliary supply rail, not the allowed logic level for `AUX_GPIO`.

Rev.1 firmware must treat these lines as role-based inputs by default and must
not expose raw TCA9555 pin control in profiles or APIs. Rev.C should add external
IO protection for user-facing TCA9555 signals:

- Series resistors.
- ESD/input protection for cabled signals.
- Level shifting or protected-input circuits where 5 V accessories are expected.
- Clear silkscreen/documentation separating 5 V supply from 3.3 V logic.

See `docs/TCA9555_EXTERNAL_IO_SAFETY.md`.

AirGuard 300 Rev.1 also assumes PMS5003 UART logic is 3.3 V-compatible and
`FAN_TACH` is open-collector/open-drain. These lines must be verified during
bring-up and included in the external module checklist. Rev.C should consider
stronger input protection on cabled UART/tach lines if the project supports more
third-party modules.

## Buzzer UX

The onboard buzzer is part of the safety and user-feedback system.

Required buzzer roles:

- Boot/setup feedback.
- Successful configuration feedback.
- Warning alert.
- Critical alarm alert.
- Lockout alert.
- Manual test feedback.

Buzzer behavior may be configurable only within safe UX limits:

- Enable/disable non-critical sounds.
- Pattern selection if hardware supports it.
- Quiet hours for non-critical sounds.

Critical alarm patterns must remain available unless a future hardware revision provides an equivalent or better alert channel.

## Liability Boundary

Documentation must clearly state that AirGuard 300 is an open hardware/open firmware project and cannot guarantee safety of user-built systems.

Users are responsible for:

- Correct wiring.
- Correct component ratings.
- Fuses and independent thermal protection.
- Safe enclosure design.
- Local electrical regulations.
- Testing modifications.
- Supervising hazardous loads.

AirGuard 300 safety logic is an assistance layer, not a substitute for proper electrical and thermal safety engineering.
