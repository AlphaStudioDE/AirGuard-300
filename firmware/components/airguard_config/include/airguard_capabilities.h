#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"

#define AIRGUARD_CAP_TEMPERATURE_INPUTS 2
#define AIRGUARD_CAP_PMS5003 1
#define AIRGUARD_CAP_FAN_PWM 1
#define AIRGUARD_CAP_FAN_PWM_REQUIRES_EXTERNAL_OPEN_DRAIN_ADAPTER 1
#define AIRGUARD_CAP_FAN_PWM_INVERTED_WITH_ADAPTER 1
#define AIRGUARD_CAP_FAN_PWM_DEFAULT_TEST_HZ 25000
#define AIRGUARD_CAP_FAN_TACH 1
#define AIRGUARD_CAP_FAN_TACH_EXPECTS_OPEN_COLLECTOR 1
#define AIRGUARD_CAP_FAN_TACH_5V_TOLERANT 0
#define AIRGUARD_CAP_CURRENT_ADC 1
#define AIRGUARD_CAP_CURRENT_DOUT_REQUIRES_VOLTAGE_DIVIDER 1
#define AIRGUARD_CAP_CURRENT_DOUT_INVERTED_WITH_DIVIDER 0
#define AIRGUARD_CAP_CURRENT_DOUT_TRUSTED 0
#define AIRGUARD_CAP_SSR_OUTPUT 1
#define AIRGUARD_CAP_RELAY_OUTPUT 1
#define AIRGUARD_CAP_MATRIX_DISPLAY 1
#define AIRGUARD_CAP_MATRIX_DISPLAY_REQUIRES_5V_BUFFER 1
#define AIRGUARD_CAP_MATRIX_DISPLAY_BUFFER_INVERTS 0
#define AIRGUARD_CAP_BUZZER 1
#define AIRGUARD_CAP_TCA9555_EXTERNAL_IO 1
#define AIRGUARD_CAP_TCA9555_EXTERNAL_IO_3V3_ONLY 1
#define AIRGUARD_CAP_TCA9555_EXTERNAL_IO_5V_TOLERANT 0
#define AIRGUARD_CAP_TCA9555_DEFAULT_INPUTS_ONLY 1
#define AIRGUARD_CAP_TCA9555_RAW_IO_ALLOWED 0
#define AIRGUARD_CAP_PMS5003_UART_REQUIRES_3V3_LOGIC 1
#define AIRGUARD_CAP_PMS5003_UART_5V_TOLERANT 0

typedef struct {
    char profile_id[32];
    char display_name[48];
    float chamber_warning_c;
    float chamber_shutdown_c;
    uint32_t max_heat_runtime_s;
    uint8_t fan_min_pwm_percent;
    bool pms5003_enabled;
    bool matrix_enabled;
    bool buzzer_enabled;
    bool guarded_heating_enabled;
} airguard_profile_t;

typedef struct {
    char ssid[33];
    char password[65];
    bool configured;
} airguard_wifi_credentials_t;

void airguard_config_make_factory_profile(airguard_profile_t *profile);
bool airguard_config_validate_profile(const airguard_profile_t *profile, char *reason, size_t reason_len);
esp_err_t airguard_config_nvs_init(void);
esp_err_t airguard_config_load_profile(airguard_profile_t *profile);
esp_err_t airguard_config_save_profile(const airguard_profile_t *profile);
esp_err_t airguard_config_load_wifi_credentials(airguard_wifi_credentials_t *credentials);
esp_err_t airguard_config_save_wifi_credentials(const airguard_wifi_credentials_t *credentials);
