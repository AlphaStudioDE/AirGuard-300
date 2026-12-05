#include "airguard_buzzer.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "airguard_board.h"

typedef struct {
    uint8_t pulses;
    uint16_t on_ms;
    uint16_t off_ms;
    uint8_t repeats;
    uint16_t repeat_gap_ms;
} buzzer_pattern_t;

static const char *TAG = "airguard_buzzer";
static bool s_enabled;

static const buzzer_pattern_t PATTERNS[] = {
    [AIRGUARD_BUZZER_EVENT_BOOT_OK] = { .pulses = 1, .on_ms = 80, .off_ms = 80, .repeats = 1, .repeat_gap_ms = 0 },
    [AIRGUARD_BUZZER_EVENT_CONFIG_SAVED] = { .pulses = 2, .on_ms = 60, .off_ms = 70, .repeats = 1, .repeat_gap_ms = 0 },
    [AIRGUARD_BUZZER_EVENT_WARNING] = { .pulses = 2, .on_ms = 120, .off_ms = 160, .repeats = 2, .repeat_gap_ms = 700 },
    [AIRGUARD_BUZZER_EVENT_ERROR] = { .pulses = 3, .on_ms = 140, .off_ms = 140, .repeats = 3, .repeat_gap_ms = 800 },
    [AIRGUARD_BUZZER_EVENT_CRITICAL] = { .pulses = 5, .on_ms = 160, .off_ms = 120, .repeats = 5, .repeat_gap_ms = 900 },
    [AIRGUARD_BUZZER_EVENT_LOCKOUT] = { .pulses = 6, .on_ms = 180, .off_ms = 100, .repeats = 6, .repeat_gap_ms = 1200 },
};

void airguard_buzzer_init(bool enabled)
{
    s_enabled = enabled;
    airguard_board_set_output_off(AIRGUARD_OUTPUT_BUZZER);
    ESP_LOGI(TAG, "buzzer %s", enabled ? "enabled" : "disabled");
}

void airguard_buzzer_set_enabled(bool enabled)
{
    s_enabled = enabled;
    if (!enabled) {
        airguard_board_set_output_off(AIRGUARD_OUTPUT_BUZZER);
    }
}

void airguard_buzzer_play(airguard_buzzer_event_t event)
{
    if (!s_enabled || event < 0 || event >= (airguard_buzzer_event_t)(sizeof(PATTERNS) / sizeof(PATTERNS[0]))) {
        return;
    }

    const buzzer_pattern_t *pattern = &PATTERNS[event];
    ESP_LOGI(TAG, "playing buzzer event %d", event);

    for (uint8_t repeat = 0; repeat < pattern->repeats; repeat++) {
        for (uint8_t pulse = 0; pulse < pattern->pulses; pulse++) {
            airguard_board_set_output_level(AIRGUARD_OUTPUT_BUZZER, true);
            vTaskDelay(pdMS_TO_TICKS(pattern->on_ms));
            airguard_board_set_output_off(AIRGUARD_OUTPUT_BUZZER);
            vTaskDelay(pdMS_TO_TICKS(pattern->off_ms));
        }
        if (repeat + 1U < pattern->repeats) {
            vTaskDelay(pdMS_TO_TICKS(pattern->repeat_gap_ms));
        }
    }
}

bool airguard_buzzer_is_enabled(void)
{
    return s_enabled;
}
