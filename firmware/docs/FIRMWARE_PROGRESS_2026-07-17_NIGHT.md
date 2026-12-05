# AirGuard 300 Firmware Progress - 2026-07-17 Night

This note records the first functional firmware pass after the PCB production
package was stabilized.

## Implemented

- Fixed AirGuard 300 Rev.1 board pin map remains the source of truth.
- Safe boot state configures high-risk outputs OFF:
  - SSR on GPIO4,
  - relay/heater enable on GPIO5,
  - buzzer on GPIO7,
  - fan PWM adapter gate on GPIO6.
- NVS initialization is active.
- Factory-safe profile is available and loaded when no saved profile exists.
- Profile validator enforces hard limits:
  - chamber warning range,
  - chamber shutdown range,
  - warning below shutdown,
  - maximum heat runtime,
  - minimum fan PWM range.
- Factory profile keeps guarded heating disabled by default.
- Safety controller exists and owns the operating mode:
  - boot,
  - setup,
  - idle,
  - heating,
  - alarm,
  - lockout.
- Safety controller prevents SSR/relay activation unless a validated guarded
  heating profile explicitly allows it.
- Chamber over-temperature and missing chamber sensor while guarded heating are
  represented as alarm/lockout paths.
- Buzzer driver exists with event patterns:
  - boot OK,
  - config saved,
  - warning,
  - error,
  - critical,
  - lockout.
- Local API status serializer exists and returns a JSON status object.
- Setup AP starts when Wi-Fi credentials are not configured:
  - SSID: `AirGuard-Setup-XXXXXX`,
  - password: `airguard300`,
  - URL: `http://10.10.10.1`.
- HTTP setup portal exists with:
  - `/`,
  - `/api/status`,
  - simple captive redirects for common phone probes.
- OTA partition layout still builds.

## Build Result

Command:

```powershell
powershell -ExecutionPolicy Bypass -NoProfile -Command ". 'C:\esp\.espressif\Espressif\frameworks\esp-idf-v5.3.5\export.ps1' | Out-Null; idf.py build"
```

Result:

- Build passed.
- Target: ESP32-S3.
- Output binary: `build/airguard300.bin`.
- Binary size: `0xc2610`.
- Smallest app partition: `0x300000`.
- Free space in OTA app partition: about 75%.

## Deliberately Not Enabled Yet

These are intentionally not active until the first physical board is measured:

- SSR/relay heating output.
- Fan PWM functional tests.
- PMS5003 UART parsing.
- MAX7219 matrix output.
- TCA9555 external IO roles.
- Current DOUT digital path.
- Any API endpoint that can directly force raw GPIO.

## Next Firmware Steps

1. Add Wi-Fi station connection using validated credentials.
2. Add safe setup form for Wi-Fi credentials.
3. Add profile editor with the same validator used by firmware.
4. Add DS18B20 temperature driver and sensor validity state.
5. Add PMS5003 UART driver after confirming 3.3 V logic on the module.
6. Add MAX7219 display driver assuming non-inverting 74AHCT125/74HCT125 buffer.
7. Add fan PWM driver using the external open-drain adapter rule.
8. Add operation plan persistence so timed heating continues after phone
   disconnects and clears itself after completion.
9. Add OTA update endpoints after authentication and rollback policy are defined.

## Safety Notes

The current firmware is intentionally conservative. It can boot, create a setup
portal, report status and play the boot buzzer pattern, but it does not perform
automatic heating. That is the correct behavior before the first assembled PCB is
measured.
