#include "input_queue.h"

#define INPUT_QUEUE_LENGTH 16
static QueueHandle_t s_input_queue;

esp_err_t input_queue_init(void)
{
    if (s_input_queue) return ESP_OK;
    s_input_queue = xQueueCreate(INPUT_QUEUE_LENGTH, sizeof(input_event_t));
    return s_input_queue ? ESP_OK : ESP_ERR_NO_MEM;
}

bool input_queue_send(const input_event_t *event, TickType_t wait_ticks)
{
    if (!s_input_queue || !event) return false;
    return xQueueSend(s_input_queue, event, wait_ticks) == pdTRUE;
}

bool input_queue_receive(input_event_t *event, TickType_t wait_ticks)
{
    if (!s_input_queue || !event) return false;
    return xQueueReceive(s_input_queue, event, wait_ticks) == pdTRUE;
}
