idf_component_register(
    SRCS
        "app_main.c"
        "platform/bus_resources.c"
        "platform/input_queue.c"
    INCLUDE_DIRS
        "."
        "platform"
        "../config"
    REQUIRES driver esp_timer
)
