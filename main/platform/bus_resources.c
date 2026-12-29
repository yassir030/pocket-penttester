#include "bus_resources.h"
#include <string.h>

esp_err_t bus_resources_init(bus_resources_t *resources)
{
    if (resources == NULL) return ESP_ERR_INVALID_ARG;
    memset(resources, 0, sizeof(*resources));
    resources->i2c = xSemaphoreCreateMutex();
    resources->spi = xSemaphoreCreateMutex();
    resources->uart = xSemaphoreCreateMutex();
    if (!resources->i2c || !resources->spi || !resources->uart) {
        bus_resources_deinit(resources);
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}

void bus_resources_deinit(bus_resources_t *resources)
{
    if (resources == NULL) return;
    if (resources->i2c) vSemaphoreDelete(resources->i2c);
    if (resources->spi) vSemaphoreDelete(resources->spi);
    if (resources->uart) vSemaphoreDelete(resources->uart);
    memset(resources, 0, sizeof(*resources));
}
