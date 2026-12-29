#include <stdbool.h>
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "platform/bus_resources.h"
#include "platform/input_queue.h"
#include "modules/wifi_diagnostics.h"

static const char *TAG = "pocket-pentester";
static bus_resources_t s_buses;

void app_main(void)
{
    ESP_LOGI(TAG, "Pocket Pentester booting (ESP32-S3)");

    esp_err_t err = bus_resources_init(&s_buses);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Bus mutex initialization failed: %s", esp_err_to_name(err));
    }

    err = input_queue_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Input queue initialization failed: %s", esp_err_to_name(err));
    }

    /* Temporary development entry point until the physical menu is available.
       This scan is passive: no association, authentication, or probe requests. */
    err = wifi_diagnostics_init();
    if (err == ESP_OK) {
        err = wifi_diagnostics_scan_and_log();
    }
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Passive Wi-Fi diagnostics unavailable: %s", esp_err_to_name(err));
    }

    /* Missing display, encoder, or radio hardware must never block boot. */
    ESP_LOGI(TAG, "Foundation boot complete; OLED and rotary UI are still pending.");
    ESP_LOGI(TAG, "Fallback diagnostics output: UART0 at 115200 baud.");

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
