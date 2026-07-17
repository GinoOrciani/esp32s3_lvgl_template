#include "screens_update.h"
#include "screens.h"
#include "scr_home.h"
#include "scr_system.h"
#include "scr_settings.h"
#include "lvgl.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "esp_log.h"

#define UPDATE_QUEUE_DEPTH 16

static const char *TAG = "screens_update";

typedef struct {
    ui_update_cmd_t cmd;
    void           *data;
} ui_cmd_msg_t;

static QueueHandle_t s_queue = NULL;

/* ------------------------------------------------------------------ */

/* Acción contextual del botón físico: depende de la pantalla activa */
static void handle_button_press(void *data)
{
    ui_screens_t current = ui_screens_get_current();

    switch (current) {
        case SCREEN_HOME:
            scr_home_force_refresh();
            break;
        case SCREEN_SYSTEM:
            scr_system_reset_heap_min();
            break;
        case SCREEN_SETTINGS:
            scr_settings_restore_defaults();
            break;
        default:
            break;
    }
}

typedef void (*handler_fn_t)(void *data);

static const handler_fn_t s_handlers[UI_UPDATE_MAX] = {
    [UI_UPDATE_BUTTON_PRESS] = handle_button_press,
};

/* ------------------------------------------------------------------ */

void ui_update_init(void)
{
    s_queue = xQueueCreate(UPDATE_QUEUE_DEPTH, sizeof(ui_cmd_msg_t));
    ESP_ERROR_CHECK(s_queue ? ESP_OK : ESP_FAIL);
}

void ui_update_cmd(ui_update_cmd_t cmd, void *data)
{
    if (!s_queue) return;
    ui_cmd_msg_t msg = { .cmd = cmd, .data = data };
    if (xQueueSend(s_queue, &msg, 0) != pdTRUE) {
        ESP_LOGW(TAG, "queue full, dropping cmd %d", (int)cmd);
    }
}

void ui_update_screens(void)
{
    if (!s_queue) return;
    ui_cmd_msg_t msg;
    while (xQueueReceive(s_queue, &msg, 0) == pdTRUE) {
        if (msg.cmd < UI_UPDATE_MAX && s_handlers[msg.cmd]) {
            s_handlers[msg.cmd](msg.data);
        }
    }
}