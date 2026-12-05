#include "airguard_capabilities.h"

#include <string.h>

#include "esp_err.h"
#include "nvs.h"
#include "nvs_flash.h"

#include "airguard_hard_limits.h"

#define AIRGUARD_PROFILE_NVS_NAMESPACE "airguard"
#define AIRGUARD_PROFILE_NVS_KEY "profile_v1"
#define AIRGUARD_WIFI_NVS_KEY "wifi_v1"

void airguard_config_make_factory_profile(airguard_profile_t *profile)
{
    if (profile == NULL) {
        return;
    }

    memset(profile, 0, sizeof(*profile));
    strlcpy(profile->profile_id, "snapmaker_u1_factory_safe", sizeof(profile->profile_id));
    strlcpy(profile->display_name, "SnapMaker U1 safe default", sizeof(profile->display_name));
    profile->chamber_warning_c = 45.0f;
    profile->chamber_shutdown_c = 55.0f;
    profile->max_heat_runtime_s = 2U * 60U * 60U;
    profile->fan_min_pwm_percent = AIRGUARD_LIMIT_FAN_MIN_PWM_PERCENT;
    profile->pms5003_enabled = true;
    profile->matrix_enabled = true;
    profile->buzzer_enabled = true;
    profile->guarded_heating_enabled = false;
}

bool airguard_config_validate_profile(const airguard_profile_t *profile, char *reason, size_t reason_len)
{
    if (profile == NULL) {
        if (reason != NULL && reason_len > 0) {
            strlcpy(reason, "profile is null", reason_len);
        }
        return false;
    }

    if (profile->chamber_warning_c < AIRGUARD_LIMIT_CHAMBER_WARNING_MIN_C ||
        profile->chamber_warning_c > AIRGUARD_LIMIT_CHAMBER_WARNING_MAX_C) {
        if (reason != NULL && reason_len > 0) {
            strlcpy(reason, "chamber warning limit outside hard validator range", reason_len);
        }
        return false;
    }

    if (profile->chamber_shutdown_c < AIRGUARD_LIMIT_CHAMBER_SHUTDOWN_MIN_C ||
        profile->chamber_shutdown_c > AIRGUARD_LIMIT_CHAMBER_SHUTDOWN_USER_MAX_C ||
        profile->chamber_shutdown_c >= AIRGUARD_LIMIT_CHAMBER_HARD_SHUTDOWN_C) {
        if (reason != NULL && reason_len > 0) {
            strlcpy(reason, "chamber shutdown limit outside hard validator range", reason_len);
        }
        return false;
    }

    if (profile->chamber_warning_c >= profile->chamber_shutdown_c) {
        if (reason != NULL && reason_len > 0) {
            strlcpy(reason, "warning temperature must be below shutdown temperature", reason_len);
        }
        return false;
    }

    if (profile->max_heat_runtime_s == 0 ||
        profile->max_heat_runtime_s > (AIRGUARD_LIMIT_SSR_MAX_CONTINUOUS_ON_MS / 1000U)) {
        if (reason != NULL && reason_len > 0) {
            strlcpy(reason, "max heat runtime exceeds SSR continuous-on limit", reason_len);
        }
        return false;
    }

    if (profile->fan_min_pwm_percent < AIRGUARD_LIMIT_FAN_MIN_PWM_PERCENT ||
        profile->fan_min_pwm_percent > AIRGUARD_LIMIT_FAN_MAX_PWM_PERCENT) {
        if (reason != NULL && reason_len > 0) {
            strlcpy(reason, "fan minimum PWM outside hard validator range", reason_len);
        }
        return false;
    }

    if (reason != NULL && reason_len > 0) {
        strlcpy(reason, "ok", reason_len);
    }
    return true;
}

esp_err_t airguard_config_nvs_init(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    return err;
}

esp_err_t airguard_config_load_profile(airguard_profile_t *profile)
{
    if (profile == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    airguard_config_make_factory_profile(profile);

    nvs_handle_t handle;
    esp_err_t err = nvs_open(AIRGUARD_PROFILE_NVS_NAMESPACE, NVS_READONLY, &handle);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        return ESP_OK;
    }
    if (err != ESP_OK) {
        return err;
    }

    size_t size = sizeof(*profile);
    airguard_profile_t loaded;
    err = nvs_get_blob(handle, AIRGUARD_PROFILE_NVS_KEY, &loaded, &size);
    nvs_close(handle);

    if (err == ESP_ERR_NVS_NOT_FOUND) {
        return ESP_OK;
    }
    if (err != ESP_OK) {
        return err;
    }
    if (size != sizeof(loaded)) {
        return ESP_ERR_INVALID_SIZE;
    }

    char reason[96];
    if (!airguard_config_validate_profile(&loaded, reason, sizeof(reason))) {
        return ESP_ERR_INVALID_STATE;
    }

    *profile = loaded;
    return ESP_OK;
}

esp_err_t airguard_config_save_profile(const airguard_profile_t *profile)
{
    char reason[96];
    if (!airguard_config_validate_profile(profile, reason, sizeof(reason))) {
        return ESP_ERR_INVALID_ARG;
    }

    nvs_handle_t handle;
    esp_err_t err = nvs_open(AIRGUARD_PROFILE_NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) {
        return err;
    }

    err = nvs_set_blob(handle, AIRGUARD_PROFILE_NVS_KEY, profile, sizeof(*profile));
    if (err == ESP_OK) {
        err = nvs_commit(handle);
    }
    nvs_close(handle);
    return err;
}

esp_err_t airguard_config_load_wifi_credentials(airguard_wifi_credentials_t *credentials)
{
    if (credentials == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    memset(credentials, 0, sizeof(*credentials));

    nvs_handle_t handle;
    esp_err_t err = nvs_open(AIRGUARD_PROFILE_NVS_NAMESPACE, NVS_READONLY, &handle);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        return ESP_OK;
    }
    if (err != ESP_OK) {
        return err;
    }

    size_t size = sizeof(*credentials);
    err = nvs_get_blob(handle, AIRGUARD_WIFI_NVS_KEY, credentials, &size);
    nvs_close(handle);

    if (err == ESP_ERR_NVS_NOT_FOUND) {
        memset(credentials, 0, sizeof(*credentials));
        return ESP_OK;
    }
    if (err != ESP_OK) {
        memset(credentials, 0, sizeof(*credentials));
        return err;
    }
    if (size != sizeof(*credentials)) {
        memset(credentials, 0, sizeof(*credentials));
        return ESP_ERR_INVALID_SIZE;
    }

    credentials->ssid[sizeof(credentials->ssid) - 1] = '\0';
    credentials->password[sizeof(credentials->password) - 1] = '\0';
    credentials->configured = credentials->ssid[0] != '\0';
    return ESP_OK;
}

esp_err_t airguard_config_save_wifi_credentials(const airguard_wifi_credentials_t *credentials)
{
    if (credentials == NULL || credentials->ssid[0] == '\0') {
        return ESP_ERR_INVALID_ARG;
    }

    airguard_wifi_credentials_t safe_copy = *credentials;
    safe_copy.ssid[sizeof(safe_copy.ssid) - 1] = '\0';
    safe_copy.password[sizeof(safe_copy.password) - 1] = '\0';
    safe_copy.configured = true;

    nvs_handle_t handle;
    esp_err_t err = nvs_open(AIRGUARD_PROFILE_NVS_NAMESPACE, NVS_READWRITE, &handle);
    if (err != ESP_OK) {
        return err;
    }

    err = nvs_set_blob(handle, AIRGUARD_WIFI_NVS_KEY, &safe_copy, sizeof(safe_copy));
    if (err == ESP_OK) {
        err = nvs_commit(handle);
    }
    nvs_close(handle);
    return err;
}
