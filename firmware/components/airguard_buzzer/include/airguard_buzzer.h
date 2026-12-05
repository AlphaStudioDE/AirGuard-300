#pragma once

#include <stdbool.h>

#include "airguard_alarm_codes.h"

typedef enum {
    AIRGUARD_BUZZER_EVENT_BOOT_OK = 0,
    AIRGUARD_BUZZER_EVENT_CONFIG_SAVED,
    AIRGUARD_BUZZER_EVENT_WARNING,
    AIRGUARD_BUZZER_EVENT_ERROR,
    AIRGUARD_BUZZER_EVENT_CRITICAL,
    AIRGUARD_BUZZER_EVENT_LOCKOUT,
} airguard_buzzer_event_t;

void airguard_buzzer_init(bool enabled);
void airguard_buzzer_set_enabled(bool enabled);
void airguard_buzzer_play(airguard_buzzer_event_t event);
bool airguard_buzzer_is_enabled(void);
