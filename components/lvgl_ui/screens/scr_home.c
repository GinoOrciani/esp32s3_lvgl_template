#include "scr_home.h"
#include "screens.h"
#include "ui_navbar.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/temperature_sensor.h"
#include "bsp_battery.h"

static const char *TAG = "scr_home";

lv_obj_t *ui_scrHome = NULL;

static lv_obj_t *lbl_battery;
static lv_obj_t *lbl_temp;
static lv_obj_t *lbl_uptime;
static lv_obj_t *status_dot;   /* círculo que cambia de color según la temperatura */
static lv_timer_t *refresh_timer;

static temperature_sensor_handle_t temp_handle = NULL;

/* Umbrales de temperatura para el indicador de estado (ajustables) */
#define TEMP_NORMAL_MAX   45.0f
#define TEMP_ALERT_MAX    60.0f

static void update_status_indicator(float temp_c)
{
    lv_color_t color;
    if (temp_c < TEMP_NORMAL_MAX) {
        color = lv_palette_main(LV_PALETTE_GREEN);     /* normal */
    } else if (temp_c < TEMP_ALERT_MAX) {
        color = lv_palette_main(LV_PALETTE_ORANGE);    /* alerta */
    } else {
        color = lv_palette_main(LV_PALETTE_RED);       /* crítico */
    }
    lv_obj_set_style_bg_color(status_dot, color, 0);
}

static void refresh_values(void)
{
    /* Batería */
    float voltaje;
    uint16_t raw;
    bsp_battery_get_voltage(&voltaje, &raw);
    int pct = (int)((voltaje - 3.0f) / (4.2f - 3.0f) * 100.0f);
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    lv_label_set_text_fmt(lbl_battery, "Bateria: %d%%", pct);

    /* Temperatura */
    float temp_c = 0;
    if (temp_handle) {
        temperature_sensor_get_celsius(temp_handle, &temp_c);
    }
    lv_label_set_text_fmt(lbl_temp, "Temp: %.1f C", temp_c);
    update_status_indicator(temp_c);

    /* Uptime */
    int64_t total_seconds = esp_timer_get_time() / 1000000;
    int hours = total_seconds / 3600;
    int minutes = (total_seconds % 3600) / 60;
    int seconds = total_seconds % 60;
    lv_label_set_text_fmt(lbl_uptime, "Uptime: %02d:%02d:%02d", hours, minutes, seconds);
}

static void refresh_timer_cb(lv_timer_t *timer)
{
    refresh_values();
}

void scr_home_prepare(void)
{
    ui_scrHome = lv_obj_create(NULL);

    status_dot = lv_obj_create(ui_scrHome);
    lv_obj_set_size(status_dot, 20, 20);
    lv_obj_set_style_radius(status_dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_align(status_dot, LV_ALIGN_TOP_RIGHT, -10, 10);

    lbl_battery = lv_label_create(ui_scrHome);
    lv_obj_align(lbl_battery, LV_ALIGN_CENTER, 0, -40);

    lbl_temp = lv_label_create(ui_scrHome);
    lv_obj_align(lbl_temp, LV_ALIGN_CENTER, 0, -10);

    lbl_uptime = lv_label_create(ui_scrHome);
    lv_obj_align(lbl_uptime, LV_ALIGN_CENTER, 0, 20);

    temperature_sensor_config_t temp_cfg = TEMPERATURE_SENSOR_CONFIG_DEFAULT(10, 50);
    temperature_sensor_install(&temp_cfg, &temp_handle);
    temperature_sensor_enable(temp_handle);
}

void scr_home_init(void)
{
    ESP_LOGD(TAG, "init");

    ui_navbar_attach(ui_scrHome);
    ui_navbar_set_active(SCREEN_HOME);

    refresh_values();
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
void scr_home_force_refresh(void)
{
    refresh_values();
}