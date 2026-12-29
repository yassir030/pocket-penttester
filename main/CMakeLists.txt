idf_component_register(
    SRCS
        "app_main.c"
        "platform/bus_resources.c"
        "platform/input_queue.c"
        "modules/wifi_diagnostics.c"
    INCLUDE_DIRS
        "."
        "platform"
        "modules"
        "../config"
    REQUIRES driver esp_timer esp_wifi esp_event esp_netif nvs_flash
)
