#include "airguard_safety.h"

#include <string.h>

#include "esp_log.h"
#include "esp_timer.h"

#include "airguard_board.h"
#include "airguard_hard_limits.h"

static const char *TAG = "airguard_safety";

static airguard_profile_t s_profile;
static airguard_safety_state_t s_state;

static void set_alarm(const char *code, airguard_mode_t mode)
{
    strlcpy(s_state.alarm_code, code, sizeof(s_state.alarm_code));
    s_state.mode = mode;
    s_state.ssr_allowed = false;
    s_state.relay_allowed = false;
    s_state.buzzer_required = true;
    s_state.plan.active = false;

    airguard_board_set_output_off(AIRGUARD_OUTPUT_SSR);
    airguard_board_set_output_off(AIRGUARD_OUTPUT_RELAY);

    if (mode == AIRGUARD_MODE_LOCKOUT) {
        s_state.lockout_latched = true;
    }

    ESP_LOGE(TAG, "safety alarm %s, mode=%s", code, airguard_safety_mode_name(mode));
}

void airguard_safety_init(const airguard_profile_t *profile)
{
    if (profile != NULL) {
        s_profile = *profile;
    } else {
        airguard_config_make_factory_profile(&s_profile);
    }

    memset(&s_state, 0, sizeof(s_state));
    s_state.mode = AIRGUARD_MODE_IDLE;
    strlcpy(s_state.alarm_code, AIRGUARD_ALARM_BOOT_OK, sizeof(s_state.alarm_code));
    s_state.fan_required = true;
    s_state.sensors.fan_tach_ok = false;
    s_state.sensors.pms5003_ok = false;

    airguard_board_set_output_off(AIRGUARD_OUTPUT_SSR);
    airguard_board_set_output_off(AIRGUARD_OUTPUT_RELAY);
    ESP_LOGI(TAG, "safety controller initialized with profile %s", s_profile.profile_id);
}

void airguard_safety_tick(uint32_t now_ms)
{
    if (s_state.lockout_latched) {
        airguard_board_set_output_off(AIRGUARD_OUTPUT_SSR);
        airguard_board_set_output_off(AIRGUARD_OUTPUT_RELAY);
        return;
    }

    if (s_state.sensors.chamber_valid &&
        s_state.sensors.chamber_c >= AIRGUARD_LIMIT_CHAMBER_HARD_SHUTDOWN_C) {
        set_alarm(AIRGUARD_ALARM_CHAMBER_OVER_LIMIT, AIRGUARD_MODE_LOCKOUT);
        return;
    }

    if (s_state.sensors.chamber_valid &&
        s_state.sensors.chamber_c >= s_profile.chamber_shutdown_c) {
        set_alarm(AIRGUARD_ALARM_CHAMBER_OVER_LIMIT, AIRGUARD_MODE_ALARM);
        return;
    }

    if (s_state.plan.active) {
        uint32_t elapsed_ms = now_ms - s_state.plan.started_at_ms;
        if (elapsed_ms >= s_state.plan.duration_s * 1000U) {
            airguard_safety_cancel_plan();
            return;
        }

        if (!s_state.sensors.chamber_valid && s_profile.guarded_heating_enabled) {
            set_alarm(AIRGUARD_ALARM_CHAMBER_SENSOR_MISSING_GUARDED_HEATING, AIRGUARD_MODE_LOCKOUT);
            return;
        }
    }

    s_state.ssr_allowed = s_state.plan.active && s_profile.guarded_heating_enabled;
    s_state.relay_allowed = s_state.ssr_allowed;
    if (!s_state.ssr_allowed) {
        airguard_board_set_output_off(AIRGUARD_OUTPUT_SSR);
        airguard_board_set_output_off(AIRGUARD_OUTPUT_RELAY);
    }
}

esp_err_t airguard_safety_start_heat_plan(float target_chamber_c, uint32_t duration_s)
{
    if (!s_profile.guarded_heating_enabled) {
        return ESP_ERR_INVALID_STATE;
    }

    if (target_chamber_c <= 0.0f || target_chamber_c >= s_profile.chamber_shutdown_c) {
        return ESP_ERR_INVALID_ARG;
    }

    if (duration_s == 0 || duration_s > s_profile.max_heat_runtime_s) {
        return ESP_ERR_INVALID_ARG;
    }

    if (!s_state.sensors.chamber_valid) {
        set_alarm(AIRGUARD_ALARM_CHAMBER_SENSOR_MISSING_GUARDED_HEATING, AIRGUARD_MODE_LOCKOUT);
        return ESP_ERR_INVALID_STATE;
    }

    s_state.plan.active = true;
    s_state.plan.duration_s = duration_s;
    s_state.plan.target_chamber_c = target_chamber_c;
    s_state.plan.started_at_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
    s_state.mode = AIRGUARD_MODE_HEATING;
    return ESP_OK;
}

void airguard_safety_cancel_plan(void)
{
    s_state.plan.active = false;
    s_state.ssr_allowed = false;
    s_state.relay_allowed = false;
    s_state.mode = s_state.lockout_latched ? AIRGUARD_MODE_LOCKOUT : AIRGUARD_MODE_IDLE;
    airguard_board_set_output_off(AIRGUARD_OUTPUT_SSR);
    airguard_board_set_output_off(AIRGUARD_OUTPUT_RELAY);
}

void airguard_safety_force_lockout(const char *alarm_code)
{
    set_alarm(alarm_code != NULL ? alarm_code : AIRGUARD_ALARM_SSR_LOCKOUT, AIRGUARD_MODE_LOCKOUT);
}

const airguard_safety_state_t *airguard_safety_get_state(void)
{
    return &s_state;
}

const char *airguard_safety_mode_name(airguard_mode_t mode)
{
    switch (mode) {
    case AIRGUARD_MODE_BOOT:
        return "boot";
    case AIRGUARD_MODE_SETUP:
        return "setup";
    case AIRGUARD_MODE_IDLE:
        return "idle";
    case AIRGUARD_MODE_HEATING:
        return "heating";
    case AIRGUARD_MODE_ALARM:
        return "alarm";
    case AIRGUARD_MODE_LOCKOUT:
        return "lockout";
    default:
        return "unknown";
    }
}
