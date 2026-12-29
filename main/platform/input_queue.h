#pragma once
#include <stdbool.h>
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef enum {
    INPUT_EVENT_ROTATE_CW = 0,
    INPUT_EVENT_ROTATE_CCW,
    INPUT_EVENT_SELECT,
    INPUT_EVENT_BACK,
    INPUT_EVENT_EXTRA,
    INPUT_EVENT_LOCK
} input_event_type_t;

typedef struct {
    input_event_type_t type;
    int32_t value;
    TickType_t tick;
} input_event_t;

esp_err_t input_queue_init(void);
bool input_queue_send(const input_event_t *event, TickType_t wait_ticks);
bool input_queue_receive(input_event_t *event, TickType_t wait_ticks);
