#include "scr_settings.h"
#include "screens.h"
#include "ui_navbar.h"
#include "screens_timeout.h"
#include "esp_log.h"
#include "bsp_display.h"

static const char *TAG = "scr_settings";

lv_obj_t *ui_scrSettings = NULL;

static lv_obj_t *slider_brightness;
static lv_obj_t *lbl_brightness_pct;
static lv_obj_t *switch_timeout;
static lv_obj_t *lbl_build_date;

#define DEFAULT_BRIGHTNESS   80
#define DEFAULT_TIMEOUT_ON   true

static void apply_brightness(int pct)
{
    bsp_display_set_brightness((uint8_t)pct);
    lv_label_set_text_fmt(lbl_brightness_pct, "%d%%", pct);
}

static void slider_event_cb(lv_event_t *e)
{
    lv_obj_t *slider = lv_event_get_target(e);
    int32_t value = lv_slider_get_value(slider);
    apply_brightness(value);
}

static void switch_event_cb(lv_event_t *e)
{
    lv_obj_t *sw = lv_event_get_target(e);
    bool enabled = lv_obj_has_state(sw, LV_STATE_CHECKED);

    /* Habilitar/deshabilitar el timeout de pantalla.
     * TIMEOUT_NEVER (0) deshabilita; usamos 30000ms como valor por defecto
     * cuando el switch está activado. */
    disp_timeout_set_off_ms(enabled ? 30000 : TIMEOUT_NEVER);
}

void scr_settings_prepare(void)
{
    ui_scrSettings = lv_obj_create(NULL);
    lv_obj_set_flex_flow(ui_scrSettings, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(ui_scrSettings, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *lbl_slider_title = lv_label_create(ui_scrSettings);
    lv_label_set_text(lbl_slider_title, "Brillo");

    slider_brightness = lv_slider_create(ui_scrSettings);
    lv_slider_set_range(slider_brightness, 0, 100);
    lv_slider_set_value(slider_brightness, DEFAULT_BRIGHTNESS, LV_ANIM_OFF);
    lv_obj_set_width(slider_brightness, 150);
    lv_obj_add_event_cb(slider_brightness, slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lbl_brightness_pct = lv_label_create(ui_scrSettings);

    lv_obj_t *lbl_switch_title = lv_label_create(ui_scrSettings);
    lv_label_set_text(lbl_switch_title, "Apagado automatico de pantalla");

    switch_timeout = lv_switch_create(ui_scrSettings);
    lv_obj_add_event_cb(switch_timeout, switch_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    lbl_build_date = lv_label_create(ui_scrSettings);
    lv_label_set_text(lbl_build_date, "Compilado: " __DATE__ " " __TIME__);
}

void scr_settings_init(void)
{
    ESP_LOGD(TAG, "init");

    ui_navbar_attach(ui_scrSettings);
    ui_navbar_set_active(SCREEN_SETTINGS);

    /* Reflejar el estado actual de brillo al entrar (no lo pisamos, solo mostramos) */
    lv_slider_set_value(slider_brightness, lv_slider_get_value(slider_brightness), LV_ANIM_OFF);
    apply_brightness(lv_slider_get_value(slider_brightness));
}

void scr_settings_uninit(void)
{
}

void scr_settings_step(void)
{
}

void scr_settings_restore_defaults(void)
{
    ESP_LOGD(TAG, "restoring defaults");

    lv_slider_set_value(slider_brightness, DEFAULT_BRIGHTNESS, LV_ANIM_ON);
    apply_brightness(DEFAULT_BRIGHTNESS);

    if (DEFAULT_TIMEOUT_ON) {
        lv_obj_add_state(switch_timeout, LV_STATE_CHECKED);
        disp_timeout_set_off_ms(30000);
    } else {
        lv_obj_clear_state(switch_timeout, LV_STATE_CHECKED);
        disp_timeout_set_off_ms(TIMEOUT_NEVER);
    }
}