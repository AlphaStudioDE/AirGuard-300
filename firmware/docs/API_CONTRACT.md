# AirGuard 300 API Contract

The public API allows web panels, mobile apps, Home Assistant integrations, scripts and future tools to communicate with AirGuard 300.

The API does not expose unsafe hardware control. All requests pass through firmware validation and the SafetyController.

## API Goals

- Stable local control API.
- No cloud requirement.
- Works with web panel and mobile apps.
- Exposes capabilities and hard limits.
- Allows profile/config validation.
- Prevents unsafe control commands.

## Versioning

All endpoints use explicit versioning:

```text
/api/v1/...
```

Future incompatible changes must use a new version.

## Required Endpoints

```text
GET  /api/v1/status
GET  /api/v1/sensors
GET  /api/v1/capabilities
GET  /api/v1/limits
GET  /api/v1/config
POST /api/v1/config/validate
POST /api/v1/config/apply
POST /api/v1/fan/set
POST /api/v1/output/test
POST /api/v1/operation/validate
POST /api/v1/operation/start
POST /api/v1/operation/cancel
GET  /api/v1/operation/active
POST /api/v1/alarm/ack
GET  /api/v1/alarms
GET  /api/v1/buzzer/policy
POST /api/v1/buzzer/test
GET  /api/v1/events
```

Optional:

```text
GET /api/v1/ws
```

for WebSocket live status events.

## Capabilities Endpoint

`GET /api/v1/capabilities`

Example response:

```json
{
  "device": "AirGuard 300",
  "board": "rev1",
  "firmware": "0.1.0",
  "api": "v1",
  "features": {
    "temperature_inputs": 2,
    "pms5003": true,
    "fan_pwm": true,
    "fan_tach": true,
    "ssr_output": true,
    "relay_output": true,
    "matrix_display": true,
    "buzzer": true
  },
  "electrical_contract": {
    "current_dout_requires_voltage_divider": true,
    "fan_pwm_requires_external_open_drain_adapter": true,
    "fan_pwm_inverted_with_adapter": true,
    "fan_tach_expects_open_collector": true,
    "matrix_display_requires_5v_buffer": true,
    "tca9555_external_io_3v3_only": true,
    "tca9555_external_io_5v_tolerant": false,
    "tca9555_raw_io_allowed": false,
    "pms5003_uart_requires_3v3_logic": true
  }
}
```

## Limits Endpoint

`GET /api/v1/limits`

Example response:

```json
{
  "temperature": {
    "chamber_shutdown_user_max_c": 65,
    "hard_shutdown_c": 70
  },
  "outputs": {
    "manual_test_max_ms": 3000,
    "ssr_boot_state": "off",
    "relay_boot_state": "off"
  },
  "fan": {
    "min_pwm_percent": 25,
    "max_pwm_percent": 100,
    "startup_boost_pwm_percent": 60
  }
}
```

## Forbidden API Surface

The API must never provide endpoints for:

- Raw GPIO write.
- Raw TCA9555 pin write.
- Disable hard limits.
- Disable sensor-failure shutdown.
- Force SSR on permanently.
- Force relay on permanently.
- Change board pin mapping.
- Upload executable scripts.

## Output Test Endpoint

`POST /api/v1/output/test`

Example request:

```json
{
  "output": "relay",
  "duration_ms": 1000,
  "confirm": "I_UNDERSTAND_THIS_IS_A_TIMED_TEST"
}
```

Firmware rules:

- Reject if confirmation text is missing.
- Clamp or reject duration above hard limit.
- Log the test.
- Automatically return output to OFF.
- Reject guarded SSR tests if required sensors are missing.

## Operation Plan Endpoints

Operation endpoints are the preferred way to start heating, filtration and post-run cycles.

The API must validate operation plans before execution.

Example request:

```json
{
  "type": "chamber_preheat",
  "target_c": 45,
  "max_duration_min": 120,
  "postrun_fan_min": 10
}
```

Firmware rules:

- Reject unsupported operation types.
- Reject values outside hard limits.
- Require chamber sensor for heating.
- Store active operation so phone/app disconnection does not interrupt it.
- Clear active operation after completion, cancellation, alarm, lockout or reboot.
- Never translate operation requests into unrestricted SSR/relay force-on behavior.

## Config Apply Flow

1. Client calls `POST /api/v1/config/validate`.
2. Firmware returns validation result and warnings.
3. Client calls `POST /api/v1/config/apply`.
4. Firmware stores config as pending.
5. Firmware runs self-test.
6. Firmware promotes config to active only if safe.

The API must never directly replace active config without validation.

## Mobile App Support

Mobile apps should use:

- `GET /capabilities` to learn device features.
- `GET /limits` to display safe ranges.
- `GET /status` and WebSocket events for live state.
- `POST /config/validate` before offering apply.

The app is a user interface. Firmware remains the safety authority.

## No Cloud Requirement

The API is local-first. Cloud services may be added later only as optional integrations.

Local safety behavior must not depend on network, cloud, phone app, or printer API availability.

## Wi-Fi Onboarding

AirGuard 300 must be configurable without a screen and without a mobile app.

Default first-boot onboarding:

```text
Setup AP SSID: AirGuard-Setup-XXXX
Setup AP password: airguard300
Setup portal IP: 10.10.10.1
Manual setup URL: http://10.10.10.1
Captive portal: enabled
Post-setup mDNS hostname: airguard-XXXX.local
```

`XXXX` is a short device identifier derived from the ESP32 Wi-Fi MAC address. It is used only to make the setup SSID and hostname unique. The setup password remains the same for all devices to keep first setup simple.

Setup AP behavior:

- If no Wi-Fi credentials exist, start setup AP.
- If connection to saved Wi-Fi fails for a defined timeout, start setup AP fallback.
- The setup portal is limited to network setup and basic status.
- The setup portal must not expose SSR, relay, output testing, hard limit editing, or unsafe hardware control.
- After successful Wi-Fi configuration, setup AP should turn off unless standalone AP mode is explicitly selected.

Optional later onboarding methods:

- USB serial service commands.
- BLE provisioning, only if it does not complicate first-run reliability.

Skipped for initial firmware:

- WPS.
