# AirGuard 300 Buzzer Policy

The buzzer is a safety and diagnostic feedback channel. It is not only a cosmetic sound output.

The buzzer must indicate:

- Setup status.
- Successful actions.
- Warnings.
- Errors.
- Critical alarms.
- Lockout state.
- Manual test confirmation.

## Severity Classes

| Severity | Meaning | Example |
|---|---|---|
| `INFO` | Non-critical confirmation | Boot OK, config saved |
| `WARNING` | Condition requires attention but operation may continue | Temperature near warning threshold |
| `ERROR` | Fault detected; affected feature may be disabled | PMS timeout, outlet sensor missing |
| `CRITICAL` | Immediate safety action required | Chamber over limit, chamber sensor missing during guarded heating |
| `LOCKOUT` | System is blocked until user acknowledgement / inspection | SSR lockout after critical alarm |
| `TEST` | Manual diagnostic feedback | Output test started |

## Default Patterns

| Severity | Pattern | Repeat |
|---|---|---|
| `INFO` | 1 short beep | Once |
| `WARNING` | 2 short beeps | Every 30 s, max 5 repeats |
| `ERROR` | 3 short beeps | Every 15 s, max 10 repeats |
| `CRITICAL` | 5 fast beeps | Every 5 s until condition clears, lockout starts, or user acknowledges; after 30 min degrade to reminder |
| `LOCKOUT` | 1 long beep + 3 short beeps | Every 10 s until acknowledge; after 5 min degrade to every 60 s |
| `TEST` | 1 medium beep | Once |

Timing constants should be firmware-owned and documented. Profiles may not redefine critical patterns into silence.

## Acknowledge Behavior

Alarm acknowledgement may silence or reduce buzzer repetition, but it must not bypass safety.

Acknowledgement rules:

- It may silence the audible pattern.
- It does not clear an alarm if the unsafe condition still exists.
- It does not unlock SSR/relay by itself.
- It does not disable hard limits.
- It must be logged.

## Quiet Hours

Quiet hours may affect non-critical sounds:

- `INFO`: may be disabled.
- `WARNING`: may be disabled or reduced.
- `ERROR`: may be reduced.
- `CRITICAL`: must remain audible unless a future hardware revision provides an equivalent reviewed alert channel.
- `LOCKOUT`: must remain audible as a reminder, but may use degraded repeat frequency.

AirGuard 300 Rev.1 uses an active buzzer, so volume control may not be available. Firmware should control pattern and repetition.

## Alarm Codes and Patterns

Every safety-relevant event should have a stable code.

Initial code groups:

| Code prefix | Group |
|---|---|
| `I` | Info |
| `W` | Warning |
| `E` | Error |
| `C` | Critical |
| `L` | Lockout |
| `T` | Test |

Initial examples:

| Code | Severity | Meaning |
|---|---|---|
| `I001` | `INFO` | Boot OK |
| `I002` | `INFO` | Configuration saved |
| `W101` | `WARNING` | Chamber temperature approaching warning threshold |
| `W102` | `WARNING` | Air quality degraded |
| `E101` | `ERROR` | Outlet temperature sensor missing |
| `E102` | `ERROR` | PMS5003 timeout |
| `E103` | `ERROR` | Display not detected |
| `C201` | `CRITICAL` | Chamber temperature over shutdown threshold |
| `C202` | `CRITICAL` | Chamber sensor missing during guarded heating |
| `C203` | `CRITICAL` | Fan tach failure during required cooling |
| `L301` | `LOCKOUT` | SSR locked out after critical alarm |
| `L302` | `LOCKOUT` | Relay locked out after critical alarm |
| `T001` | `TEST` | Manual output test started |

The UI, API, event log and documentation should use the same codes.

## API Requirements

The API should expose:

```text
GET  /api/v1/alarms
POST /api/v1/alarm/ack
GET  /api/v1/buzzer/policy
POST /api/v1/buzzer/test
```

`POST /api/v1/buzzer/test` may only play safe test patterns and must not alter alarm state.

## Safety Rule

The buzzer is an alert channel. It is never the only safety mechanism.

SSR/relay shutdown, fan safe mode, lockout, event logging and API alarm state must work even if the buzzer fails or is disconnected.
