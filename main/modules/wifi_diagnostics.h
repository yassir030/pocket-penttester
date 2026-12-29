#pragma once

#include "esp_err.h"

/* Passive, receive-only Wi-Fi environment scan. Never associates or transmits. */
esp_err_t wifi_diagnostics_init(void);
esp_err_t wifi_diagnostics_scan_and_log(void);
