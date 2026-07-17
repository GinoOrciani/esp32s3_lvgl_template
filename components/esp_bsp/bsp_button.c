#include "bsp_button.h"
#include "iot_button.h"
#include "button_gpio.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "bsp_button";
static void (*s_user_cb)(void) = NULL;

static void button_click_cb(void *arg, void *data)
{
    if (s_user_cb) {
        s_user_cb();
    }
}

void bsp_button_init(void (*on_click_cb)(void))
{
    s_user_cb = on_click_cb;

    button_config_t btn_cfg = {0};

    button_gpio_config_t gpio_cfg = {
        .gpio_num = BSP_PIN_BUTTON,
        .active_level = 0,   /* botón a GND cuando se presiona */
    };

    button_handle_t btn = NULL;
    esp_err_t err = iot_button_new_gpio_device(&btn_cfg, &gpio_cfg, &btn);
    if (err != ESP_OK || !btn) {
        ESP_LOGE(TAG, "failed to create button: %d", err);
        return;
    }

    iot_button_register_cb(btn, BUTTON_SINGLE_CLICK, NULL, button_click_cb, NULL);
}