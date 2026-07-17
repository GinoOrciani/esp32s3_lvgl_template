#include "scr_home.h"
#include "screens.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/temperature_sensor.h"
#include "bsp_battery.h"

static const char *TAG = "scr_home";

lv_obj_t *ui_scrHome = NULL;

static lv_obj_t *arc_battery;
static lv_obj_t *lbl_battery_pct;
static lv_obj_t *lbl_temp;
static lv_obj_t *lbl_uptime;
static lv_timer_t *refresh_timer;

static temperature_sensor_handle_t temp_handle = NULL;

static void update_battery(void)
{
    float voltaje;
    uint16_t raw;
    bsp_battery_get_voltage(&voltaje, &raw);

    /* Ajustá este rango a tu batería real (ej. Li-ion 3.0V-4.2V) */
    int pct = (int)((voltaje - 3.0f) / (4.2f - 3.0f) * 100.0f);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;

    lv_arc_set_value(arc_battery, pct);
    lv_label_set_text_fmt(lbl_battery_pct, "%d%%", pct);
}

static void update_temperature(void)
{
    float temp_c = 0;
    if (temp_handle) {
        temperature_sensor_get_celsius(temp_handle, &temp_c);
    }
    lv_label_set_text_fmt(lbl_temp, "%.1f °C", temp_c);
}

static void update_uptime(void)
{
    int64_t us = esp_timer_get_time();
    int64_t total_seconds = us / 1000000;
    int hours = total_seconds / 3600;
    int minutes = (total_seconds % 3600) / 60;
    int seconds = total_seconds % 60;

    lv_label_set_text_fmt(lbl_uptime, "%02d:%02d:%02d", hours, minutes, seconds);
}

static void refresh_timer_cb(lv_timer_t *timer)
{
    update_battery();
    update_temperature();
    update_uptime();
}

void scr_home_prepare(void)
{
    ui_scrHome = lv_obj_create(NULL);

    arc_battery = lv_arc_create(ui_scrHome);
    lv_obj_set_size(arc_battery, 120, 120);
    lv_arc_set_range(arc_battery, 0, 100);
    lv_obj_align(arc_battery, LV_ALIGN_CENTER, 0, -40);

    lbl_battery_pct = lv_label_create(ui_scrHome);
    lv_obj_align_to(lbl_battery_pct, arc_battery, LV_ALIGN_CENTER, 0, 0);

    lbl_temp = lv_label_create(ui_scrHome);
    lv_obj_align(lbl_temp, LV_ALIGN_CENTER, 0, 50);

    lbl_uptime = lv_label_create(ui_scrHome);
    lv_obj_align(lbl_uptime, LV_ALIGN_CENTER, 0, 75);

    /* Inicializar sensor de temperatura interno una sola vez */
    temperature_sensor_config_t temp_cfg = TEMPERATURE_SENSOR_CONFIG_DEFAULT(10, 50);
    temperature_sensor_install(&temp_cfg, &temp_handle);
    temperature_sensor_enable(temp_handle);
}

void scr_home_init(void)
{
    ESP_LOGD(TAG, "init");

    /* Refresco inmediato al entrar + cada 1s */
    update_battery();
    update_temperature();
    update_uptime();

    refresh_timer = lv_timer_create(refresh_timer_cb, 1000, NULL);
}

void scr_home_uninit(void)
{
    if (refresh_timer) {
        lv_timer_del(refresh_timer);
        refresh_timer = NULL;
    }
}

void scr_home_step(void)
{
}