#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"

#include "airguard_board.h"
#include "airguard_capabilities.h"
#include "airguard_hard_limits.h"
#include "airguard_alarm_codes.h"
#include "airguard_safety.h"
#include "airguard_buzzer.h"
#include "airguard_api.h"
#include "airguard_setup.h"

static const char *TAG = "airguard300";

static void log_capabilities(void)
{
    ESP_LOGI(TAG, "Device: %s", AIRGUARD_DEVICE_NAME);
    ESP_LOGI(TAG, "Board: %s", AIRGUARD_BOARD_REVISION);
    ESP_LOGI(TAG, "Temperature inputs: %d", AIRGUARD_CAP_TEMPERATURE_INPUTS);
    ESP_LOGI(TAG, "PMS5003: %s", AIRGUARD_CAP_PMS5003 ? "yes" : "no");
    ESP_LOGI(TAG, "Fan PWM/TACH: %s/%s",
             AIRGUARD_CAP_FAN_PWM ? "yes" : "no",
             AIRGUARD_CAP_FAN_TACH ? "yes" : "no");
    ESP_LOGI(TAG, "Fan PWM adapter/inverted/default Hz: %s/%s/%d",
             AIRGUARD_CAP_FAN_PWM_REQUIRES_EXTERNAL_OPEN_DRAIN_ADAPTER ? "yes" : "no",
             AIRGUARD_CAP_FAN_PWM_INVERTED_WITH_ADAPTER ? "yes" : "no",
             AIRGUARD_CAP_FAN_PWM_DEFAULT_TEST_HZ);
    ESP_LOGI(TAG, "Fan tach open-collector/5V tolerant: %s/%s",
             AIRGUARD_CAP_FAN_TACH_EXPECTS_OPEN_COLLECTOR ? "yes" : "no",
             AIRGUARD_CAP_FAN_TACH_5V_TOLERANT ? "yes" : "no");
    ESP_LOGI(TAG, "Current sensing ADC/DOUT trusted: %s/%s",
             AIRGUARD_CAP_CURRENT_ADC ? "yes" : "no",
             AIRGUARD_CAP_CURRENT_DOUT_TRUSTED ? "yes" : "no");
    ESP_LOGI(TAG, "Current DOUT voltage divider/inverted: %s/%s",
             AIRGUARD_CAP_CURRENT_DOUT_REQUIRES_VOLTAGE_DIVIDER ? "yes" : "no",
             AIRGUARD_CAP_CURRENT_DOUT_INVERTED_WITH_DIVIDER ? "yes" : "no");
    ESP_LOGI(TAG, "SSR/relay: %s/%s",
             AIRGUARD_CAP_SSR_OUTPUT ? "yes" : "no",
             AIRGUARD_CAP_RELAY_OUTPUT ? "yes" : "no");
    ESP_LOGI(TAG, "Display/buzzer: %s/%s",
             AIRGUARD_CAP_MATRIX_DISPLAY ? "yes" : "no",
             AIRGUARD_CAP_BUZZER ? "yes" : "no");
    ESP_LOGI(TAG, "Display 5V buffer/inverted: %s/%s",
             AIRGUARD_CAP_MATRIX_DISPLAY_REQUIRES_5V_BUFFER ? "yes" : "no",
             AIRGUARD_CAP_MATRIX_DISPLAY_BUFFER_INVERTS ? "yes" : "no");
    ESP_LOGI(TAG, "TCA9555 external IO 3V3-only/5V tolerant/raw allowed: %s/%s/%s",
             AIRGUARD_CAP_TCA9555_EXTERNAL_IO_3V3_ONLY ? "yes" : "no",
             AIRGUARD_CAP_TCA9555_EXTERNAL_IO_5V_TOLERANT ? "yes" : "no",
             AIRGUARD_CAP_TCA9555_RAW_IO_ALLOWED ? "yes" : "no");
    ESP_LOGI(TAG, "PMS5003 UART requires 3V3 logic/5V tolerant: %s/%s",
             AIRGUARD_CAP_PMS5003_UART_REQUIRES_3V3_LOGIC ? "yes" : "no",
             AIRGUARD_CAP_PMS5003_UART_5V_TOLERANT ? "yes" : "no");
}

static void log_hard_limits(void)
{
    ESP_LOGI(TAG, "User chamber shutdown max: %.1f C",
             AIRGUARD_LIMIT_CHAMBER_SHUTDOWN_USER_MAX_C);
    ESP_LOGI(TAG, "Hard chamber shutdown: %.1f C",
             AIRGUARD_LIMIT_CHAMBER_HARD_SHUTDOWN_C);
    ESP_LOGI(TAG, "Manual output test max: %u ms",
             AIRGUARD_LIMIT_MANUAL_TEST_MAX_MS);
    ESP_LOGI(TAG, "Setup AP URL: http://%s",
             AIRGUARD_SETUP_AP_IP);
}

static void log_board_pin_map(void)
{
    ESP_LOGI(TAG, "Output GPIO map: SSR=%d relay=%d buzzer=%d fan_pwm=%d",
             airguard_board_output_gpio(AIRGUARD_OUTPUT_SSR),
             airguard_board_output_gpio(AIRGUARD_OUTPUT_RELAY),
             airguard_board_output_gpio(AIRGUARD_OUTPUT_BUZZER),
             airguard_board_output_gpio(AIRGUARD_OUTPUT_FAN_PWM));
    ESP_LOGI(TAG, "Output load inversion: SSR=%d relay=%d buzzer=%d fan_pwm=%d",
             airguard_board_output_inverted_at_load(AIRGUARD_OUTPUT_SSR),
             airguard_board_output_inverted_at_load(AIRGUARD_OUTPUT_RELAY),
             airguard_board_output_inverted_at_load(AIRGUARD_OUTPUT_BUZZER),
             airguard_board_output_inverted_at_load(AIRGUARD_OUTPUT_FAN_PWM));
    ESP_LOGI(TAG, "Input GPIO map: current_adc=%d current_dout=%d chamber=%d outlet=%d fan_tach=%d tca_int=%d vbus=%d",
             airguard_board_input_gpio(AIRGUARD_INPUT_CURRENT_ADC),
             airguard_board_input_gpio(AIRGUARD_INPUT_CURRENT_DOUT),
             airguard_board_input_gpio(AIRGUARD_INPUT_TEMP_CHAMBER),
             airguard_board_input_gpio(AIRGUARD_INPUT_TEMP_OUTLET),
             airguard_board_input_gpio(AIRGUARD_INPUT_FAN_TACH),
             airguard_board_input_gpio(AIRGUARD_INPUT_TCA_INT),
             airguard_board_input_gpio(AIRGUARD_INPUT_USB_VBUS_DET));
    ESP_LOGI(TAG, "Bus GPIO map: display=%d/%d/%d i2c=%d/%d pms=%d/%d set=%d rst=%d usb=%d/%d uart0=%d/%d boot=%d",
             airguard_board_bus_gpio(AIRGUARD_BUS_DISPLAY_DIN),
             airguard_board_bus_gpio(AIRGUARD_BUS_DISPLAY_CLK),
             airguard_board_bus_gpio(AIRGUARD_BUS_DISPLAY_CS),
             airguard_board_bus_gpio(AIRGUARD_BUS_I2C_SDA),
             airguard_board_bus_gpio(AIRGUARD_BUS_I2C_SCL),
             airguard_board_bus_gpio(AIRGUARD_BUS_PMS_RX_FROM_SENSOR),
             airguard_board_bus_gpio(AIRGUARD_BUS_PMS_TX_TO_SENSOR),
             airguard_board_bus_gpio(AIRGUARD_BUS_PMS_SET),
             airguard_board_bus_gpio(AIRGUARD_BUS_PMS_RESET),
             airguard_board_bus_gpio(AIRGUARD_BUS_USB_D_MINUS),
             airguard_board_bus_gpio(AIRGUARD_BUS_USB_D_PLUS),
             airguard_board_bus_gpio(AIRGUARD_BUS_UART0_TX),
             airguard_board_bus_gpio(AIRGUARD_BUS_UART0_RX),
             airguard_board_bus_gpio(AIRGUARD_BUS_BOOT));
}

void app_main(void)
{
    ESP_LOGI(TAG, "AirGuard 300 firmware booting");

    airguard_board_apply_safe_boot_state();
    ESP_ERROR_CHECK(airguard_config_nvs_init());

    airguard_profile_t profile;
    esp_err_t profile_err = airguard_config_load_profile(&profile);
    if (profile_err != ESP_OK) {
        ESP_LOGW(TAG, "profile load failed (%s); using factory-safe profile",
                 esp_err_to_name(profile_err));
        airguard_config_make_factory_profile(&profile);
    }

    char validation_reason[96];
    if (!airguard_config_validate_profile(&profile, validation_reason, sizeof(validation_reason))) {
        ESP_LOGE(TAG, "invalid profile: %s; falling back to factory-safe profile", validation_reason);
        airguard_config_make_factory_profile(&profile);
    }

    airguard_safety_init(&profile);
    airguard_buzzer_init(profile.buzzer_enabled);
    airguard_api_init();
    ESP_ERROR_CHECK(airguard_setup_start_if_needed(false));

    log_board_pin_map();
    log_capabilities();
    log_hard_limits();

    ESP_LOGI(TAG, "Active profile: %s (%s)", profile.profile_id, profile.display_name);
    ESP_LOGI(TAG, "Guarded heating: %s", profile.guarded_heating_enabled ? "enabled" : "disabled");
    ESP_LOGI(TAG, "Setup portal: %s", airguard_setup_is_running() ? "running" : "not running");
    ESP_LOGI(TAG, "High-risk outputs remain OFF unless the safety controller explicitly allows them.");
    airguard_buzzer_play(AIRGUARD_BUZZER_EVENT_BOOT_OK);

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(5000));
        uint32_t now_ms = (uint32_t)(esp_timer_get_time() / 1000ULL);
        airguard_safety_tick(now_ms);

        char status_json[256];
        if (airguard_api_make_status_json(status_json, sizeof(status_json)) == ESP_OK) {
            ESP_LOGI(TAG, "heartbeat: %s", status_json);
        } else {
            ESP_LOGI(TAG, "heartbeat: status serializer failed");
        }
    }
}
