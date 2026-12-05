#include "airguard_setup.h"

#include <stdio.h>
#include <string.h>

#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "lwip/inet.h"

#include "airguard_api.h"
#include "airguard_capabilities.h"
#include "airguard_hard_limits.h"

static const char *TAG = "airguard_setup";
static bool s_running;
static httpd_handle_t s_httpd;

static esp_err_t status_handler(httpd_req_t *req)
{
    char json[320];
    esp_err_t err = airguard_api_make_status_json(json, sizeof(json));
    if (err != ESP_OK) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "status unavailable");
        return ESP_OK;
    }

    httpd_resp_set_type(req, "application/json");
    httpd_resp_sendstr(req, json);
    return ESP_OK;
}

static esp_err_t root_handler(httpd_req_t *req)
{
    static const char html[] =
        "<!doctype html><html><head><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
        "<title>AirGuard 300 Setup</title>"
        "<style>body{font-family:system-ui,sans-serif;background:#202124;color:#f3f4f6;margin:2rem;line-height:1.45}"
        "code,pre{background:#111;padding:.3rem .45rem;border-radius:.25rem}a{color:#8ab4f8}</style></head>"
        "<body><h1>AirGuard 300</h1>"
        "<p>Safety-first setup portal. High-risk outputs are locked by firmware safety rules.</p>"
        "<p>Manual URL: <code>http://10.10.10.1</code></p>"
        "<p>Status endpoint: <a href=\"/api/status\">/api/status</a></p>"
        "<p>Wi-Fi/profile editor will be added after the safety API accepts only validated configuration.</p>"
        "</body></html>";

    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, html, HTTPD_RESP_USE_STRLEN);
    return ESP_OK;
}

static esp_err_t captive_handler(httpd_req_t *req)
{
    httpd_resp_set_status(req, "302 Found");
    httpd_resp_set_hdr(req, "Location", "http://10.10.10.1/");
    httpd_resp_send(req, NULL, 0);
    return ESP_OK;
}

static esp_err_t start_http_server(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.lru_purge_enable = true;

    esp_err_t err = httpd_start(&s_httpd, &config);
    if (err != ESP_OK) {
        return err;
    }

    const httpd_uri_t root = {
        .uri = "/",
        .method = HTTP_GET,
        .handler = root_handler,
    };
    const httpd_uri_t status = {
        .uri = "/api/status",
        .method = HTTP_GET,
        .handler = status_handler,
    };
    const httpd_uri_t generate_204 = {
        .uri = "/generate_204",
        .method = HTTP_GET,
        .handler = captive_handler,
    };
    const httpd_uri_t hot_spot = {
        .uri = "/hotspot-detect.html",
        .method = HTTP_GET,
        .handler = captive_handler,
    };

    ESP_ERROR_CHECK(httpd_register_uri_handler(s_httpd, &root));
    ESP_ERROR_CHECK(httpd_register_uri_handler(s_httpd, &status));
    ESP_ERROR_CHECK(httpd_register_uri_handler(s_httpd, &generate_204));
    ESP_ERROR_CHECK(httpd_register_uri_handler(s_httpd, &hot_spot));
    return ESP_OK;
}

static esp_err_t configure_setup_ip(esp_netif_t *ap_netif)
{
    esp_netif_ip_info_t ip_info = {0};
    ip_info.ip.addr = ipaddr_addr(AIRGUARD_SETUP_AP_IP);
    ip_info.gw.addr = ipaddr_addr(AIRGUARD_SETUP_AP_IP);
    ip_info.netmask.addr = ipaddr_addr("255.255.255.0");

    ESP_ERROR_CHECK(esp_netif_dhcps_stop(ap_netif));
    ESP_ERROR_CHECK(esp_netif_set_ip_info(ap_netif, &ip_info));
    ESP_ERROR_CHECK(esp_netif_dhcps_start(ap_netif));
    return ESP_OK;
}

esp_err_t airguard_setup_start_if_needed(bool force_setup)
{
    if (s_running) {
        return ESP_OK;
    }

    airguard_wifi_credentials_t credentials;
    esp_err_t err = airguard_config_load_wifi_credentials(&credentials);
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "wifi credential load failed: %s; entering setup AP", esp_err_to_name(err));
        memset(&credentials, 0, sizeof(credentials));
    }

    if (credentials.configured && !force_setup) {
        ESP_LOGI(TAG, "wifi credentials exist; setup AP not started");
        return ESP_OK;
    }

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_t *ap_netif = esp_netif_create_default_wifi_ap();

    wifi_init_config_t init_cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init_cfg));
    ESP_ERROR_CHECK(configure_setup_ip(ap_netif));

    uint8_t mac[6];
    ESP_ERROR_CHECK(esp_read_mac(mac, ESP_MAC_WIFI_SOFTAP));

    char ssid[33];
    snprintf(ssid, sizeof(ssid), "%s-%02X%02X%02X",
             AIRGUARD_SETUP_AP_SSID_PREFIX, mac[3], mac[4], mac[5]);

    wifi_config_t ap_config = {0};
    strlcpy((char *)ap_config.ap.ssid, ssid, sizeof(ap_config.ap.ssid));
    strlcpy((char *)ap_config.ap.password, AIRGUARD_SETUP_AP_PASSWORD, sizeof(ap_config.ap.password));
    ap_config.ap.ssid_len = strlen(ssid);
    ap_config.ap.channel = 6;
    ap_config.ap.max_connection = 4;
    ap_config.ap.authmode = WIFI_AUTH_WPA_WPA2_PSK;
    ap_config.ap.pmf_cfg.required = false;

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_ERROR_CHECK(start_http_server());
    s_running = true;

    ESP_LOGW(TAG, "setup AP started: ssid=%s password=%s url=http://%s",
             ssid, AIRGUARD_SETUP_AP_PASSWORD, AIRGUARD_SETUP_AP_IP);
    return ESP_OK;
}

bool airguard_setup_is_running(void)
{
    return s_running;
}
