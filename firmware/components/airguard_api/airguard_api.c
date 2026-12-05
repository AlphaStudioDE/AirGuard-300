#include "airguard_api.h"

#include <stdio.h>

#include "esp_log.h"

#include "airguard_board.h"
#include "airguard_buzzer.h"
#include "airguard_safety.h"

static const char *TAG = "airguard_api";

void airguard_api_init(void)
{
    ESP_LOGI(TAG, "local API status serializer initialized");
}

esp_err_t airguard_api_make_status_json(char *buffer, size_t buffer_len)
{
    if (buffer == NULL || buffer_len == 0) {
        return ESP_ERR_INVALID_ARG;
    }

    const airguard_safety_state_t *state = airguard_safety_get_state();
    int written = snprintf(
        buffer,
        buffer_len,
        "{"
        "\"device\":\"%s\","
        "\"board\":\"%s\","
        "\"mode\":\"%s\","
        "\"alarm\":\"%s\","
        "\"lockout\":%s,"
        "\"plan_active\":%s,"
        "\"ssr_allowed\":%s,"
        "\"relay_allowed\":%s,"
        "\"buzzer_enabled\":%s"
        "}",
        AIRGUARD_DEVICE_NAME,
        AIRGUARD_BOARD_REVISION,
        airguard_safety_mode_name(state->mode),
        state->alarm_code,
        state->lockout_latched ? "true" : "false",
        state->plan.active ? "true" : "false",
        state->ssr_allowed ? "true" : "false",
        state->relay_allowed ? "true" : "false",
        airguard_buzzer_is_enabled() ? "true" : "false");

    if (written < 0 || (size_t)written >= buffer_len) {
        return ESP_ERR_NO_MEM;
    }

    return ESP_OK;
}
