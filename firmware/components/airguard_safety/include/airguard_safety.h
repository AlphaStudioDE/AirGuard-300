#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"

#include "airguard_alarm_codes.h"
#include "airguard_capabilities.h"

typedef enum {
    AIRGUARD_MODE_BOOT = 0,
    AIRGUARD_MODE_SETUP,
    AIRGUARD_MODE_IDLE,
    AIRGUARD_MODE_HEATING,
    AIRGUARD_MODE_ALARM,
    AIRGUARD_MODE_LOCKOUT,
} airguard_mode_t;

typedef struct {
    float chamber_c;
    float outlet_c;
    bool chamber_valid;
    bool outlet_valid;
    bool fan_tach_ok;
    bool pms5003_ok;
} airguard_sensor_snapshot_t;

typedef struct {
    bool active;
    uint32_t duration_s;
    float target_chamber_c;
    uint32_t started_at_ms;
} airguard_operation_plan_t;

typedef struct {
    airguard_mode_t mode;
    char alarm_code[8];
    bool ssr_allowed;
    bool relay_allowed;
    bool fan_required;
    bool buzzer_required;
    bool lockout_latched;
    airguard_operation_plan_t plan;
    airguard_sensor_snapshot_t sensors;
} airguard_safety_state_t;

void airguard_safety_init(const airguard_profile_t *profile);
void airguard_safety_tick(uint32_t now_ms);
esp_err_t airguard_safety_start_heat_plan(float target_chamber_c, uint32_t duration_s);
void airguard_safety_cancel_plan(void);
void airguard_safety_force_lockout(const char *alarm_code);
const airguard_safety_state_t *airguard_safety_get_state(void);
const char *airguard_safety_mode_name(airguard_mode_t mode);
