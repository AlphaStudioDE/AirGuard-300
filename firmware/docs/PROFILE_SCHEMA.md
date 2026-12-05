# AirGuard 300 Profile and Configuration Contract

Profiles make AirGuard 300 adaptable to different 3D printers without exposing unsafe low-level hardware control.

SnapMaker U1 is the first official profile, but the firmware is designed to work in standalone mode with printers that use Klipper, Marlin, RepRapFirmware, closed firmware, or unknown firmware.

## Configuration Layers

## 1. Board Definition

Compiled into firmware. Not editable by users.

Defines:

- ESP32-S3 pins.
- TCA9555 pins.
- Connector functions.
- Electrical output types.
- Driver availability.
- Safety hard limits.

## 2. Safety Policy

Compiled into firmware. Not editable by users.

Defines:

- Hard shutdown rules.
- Sensor-failure behavior.
- Output role restrictions.
- Manual-test limits.
- Safe boot behavior.

## 3. Printer Profile

Preset behavior for a printer or enclosure type.

Examples:

- `snapmaker_u1`
- `generic_enclosure`
- `voron_generic`
- `bambu_generic`

Profiles contain recommended defaults and allowed ranges, not raw pins.

## 4. Installation Configuration

User-selected setup for actual connected modules and desired behavior.

This layer is editable, but only within schema and safety validator rules.

## Electrical Contract

Profiles may describe which supported modules are installed, but they must not
change the electrical limits of the AirGuard 300 Rev.1 PCB.

The profile validator must reject any profile that assumes:

- 5 V logic on ESP32-S3 GPIO.
- 5 V logic on TCA9555 external IO.
- Direct fan PWM connection without the Rev.1 open-drain adapter.
- Direct `CURRENT_DOUT` connection without the Rev.1 voltage-divider workaround
  or a proven 3.3 V/open-drain module.
- Direct 5 V MAX7219 module connection without the display buffer.
- Raw GPIO or raw TCA9555 pin ownership by a user profile.

Module profiles must state the expected connector, signal voltage and output
type where an external module drives an AirGuard input.

## Configuration Example

```json
{
  "schema_version": 1,
  "profile_id": "snapmaker_u1",
  "device_name": "AirGuard 300",
  "operation_mode": "standalone",
  "print_detection": {
    "method": "manual"
  },
  "modules": {
    "temperature_chamber": {
      "connector": "J5",
      "enabled": true
    },
    "temperature_outlet": {
      "connector": "J6",
      "enabled": true
    },
    "pms5003": {
      "connector": "J8",
      "enabled": true
    },
    "display": {
      "connector": "J9",
      "enabled": true
    }
  },
  "fan": {
    "mode": "auto_safe",
    "min_pwm_percent": 35,
    "max_pwm_percent": 100,
    "postrun_minutes": 10
  },
  "outputs": {
    "ssr": {
      "role": "heater_enable_guarded",
      "enabled": true
    },
    "relay": {
      "role": "disabled",
      "enabled": false
    }
  },
  "limits": {
    "chamber_warning_c": 50,
    "chamber_shutdown_c": 60
  }
}
```

## Connector Role Rules

Connector names are allowed in configuration only as logical module locations.

Allowed:

```json
"temperature_chamber": {
  "connector": "J5"
}
```

Forbidden:

```json
"relay_pin": 12
```

The firmware owns all pin mapping.

## Profile Validation Rules

The validator must reject configurations when:

- Schema version is unsupported.
- Unknown connector is used.
- Connector is used for an incompatible module.
- `chamber_warning_c >= chamber_shutdown_c`.
- `chamber_shutdown_c` exceeds the firmware allowed maximum.
- SSR guarded role is enabled without a chamber temperature sensor.
- Manual test duration exceeds the firmware maximum.
- Fan PWM values are outside firmware limits.
- Output role is not in the allowlist.
- Print detection method requires a module that is disabled.

## Print Detection Methods

Initial allowlist:

- `manual`
- `temperature_rise`
- `current_sensor`
- `logic_input`
- `api_integration`

`api_integration` is optional and must not be required for basic standalone operation.

## Profile Types

Profiles should be classified:

- `official`: maintained by the project.
- `community_reviewed`: reviewed but not official.
- `experimental`: use with caution.

The creator UI should show this classification clearly.

## User-Visible Hard Limits

The config creator must show hard limits as read-only values.

Example:

```text
Chamber shutdown:
Recommended: 60 C
User allowed range: 40-65 C
Firmware emergency cutoff: 70 C
If exceeded: SSR off, relay off, fan safe mode, alarm lockout
```

## Standalone First

Every profile must be usable without printer API access unless explicitly marked as integration-only.

AirGuard should work as an external safety and filtration controller even when the printer firmware is closed or unknown.
