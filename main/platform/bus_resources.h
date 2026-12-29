#pragma once
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

typedef struct {
    SemaphoreHandle_t i2c;
    SemaphoreHandle_t spi;
    SemaphoreHandle_t uart;
} bus_resources_t;

esp_err_t bus_resources_init(bus_resources_t *resources);
void bus_resources_deinit(bus_resources_t *resources);
