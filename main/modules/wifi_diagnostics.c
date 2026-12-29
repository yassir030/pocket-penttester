#include "wifi_diagnostics.h"

#include <stdbool.h>
#include <inttypes.h>
#include <string.h>

#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

static const char *TAG = "wifi-diagnostics";
static bool s_initialized;

static const char *auth_name(wifi_auth_mode_t auth)
{
    switch (auth) {
    case WIFI_AUTH_OPEN: return "Open";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2-Enterprise";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
    default: return "Unknown";
    }
}

esp_err_t wifi_diagnostics_init(void)
{
    if (s_initialized) return ESP_OK;

    esp_err_t err = nvs_flash_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "NVS init failed: %s", esp_err_to_name(err));
        return err;
    }

    err = esp_netif_init();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) return err;

    err = esp_event_loop_create_default();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) return err;

    if (esp_netif_create_default_wifi_sta() == NULL) {
        ESP_LOGE(TAG, "Could not create default Wi-Fi station interface");
        return ESP_FAIL;
    }

    wifi_init_config_t init_cfg = WIFI_INIT_CONFIG_DEFAULT();
    err = esp_wifi_init(&init_cfg);
    if (err != ESP_OK) return err;

    err = esp_wifi_set_mode(WIFI_MODE_STA);
    if (err != ESP_OK) return err;

    err = esp_wifi_start();
    if (err != ESP_OK) return err;

    s_initialized = true;
    ESP_LOGI(TAG, "Passive Wi-Fi diagnostics ready (no network connection)");
    return ESP_OK;
}

esp_err_t wifi_diagnostics_scan_and_log(void)
{
    if (!s_initialized) return ESP_ERR_INVALID_STATE;

    wifi_scan_config_t scan_cfg = {
        .ssid = NULL,
        .bssid = NULL,
        .channel = 0,
        .show_hidden = true,
        .scan_type = WIFI_SCAN_TYPE_PASSIVE,
        .scan_time.passive = 120
    };

    ESP_LOGI(TAG, "Starting passive channel scan...");
    esp_err_t err = esp_wifi_scan_start(&scan_cfg, true);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Scan failed: %s", esp_err_to_name(err));
        return err;
    }

    uint16_t count = 0;
    err = esp_wifi_scan_get_ap_num(&count);
    if (err != ESP_OK) return err;

    const uint16_t limit = count > 30 ? 30 : count;
    wifi_ap_record_t records[30];
    memset(records, 0, sizeof(records));
    uint16_t retrieved = limit;

    if (limit > 0) {
        err = esp_wifi_scan_get_ap_records(&retrieved, records);
        if (err != ESP_OK) return err;
    }

    ESP_LOGI(TAG, "Found %u access point(s); showing %u", count, retrieved);
    for (uint16_t i = 0; i < retrieved; ++i) {
        char ssid[33] = {0};
        memcpy(ssid, records[i].ssid, sizeof(records[i].ssid));
        ESP_LOGI(TAG, "%02u | %-32s | RSSI %d dBm | CH %u | %s | " 
                 "%02x:%02x:%02x:%02x:%02x:%02x",
                 (unsigned)(i + 1), ssid, records[i].rssi,
                 records[i].primary, auth_name(records[i].authmode),
                 records[i].bssid[0], records[i].bssid[1],
                 records[i].bssid[2], records[i].bssid[3],
                 records[i].bssid[4], records[i].bssid[5]);
    }
    return ESP_OK;
}
