#include <stdbool.h>
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "platform/bus_resources.h"
#include "platform/input_queue.h"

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

    /* Hardware drivers are brought up independently in later phases.
       Missing peripherals must never prevent the base firmware from booting. */
    ESP_LOGI(TAG, "Phase 1 foundation ready; display and input drivers pending.");
    ESP_LOGI(TAG, "Fallback console: UART0 at 115200 baud.");

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
