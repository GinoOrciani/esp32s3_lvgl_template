#include "scr_splash.h"
#include "screens.h"
#include "esp_log.h"
#include "bsp_display.h"

static const char *TAG = "scr_splash";

lv_obj_t *ui_scrSplash = NULL;
static lv_obj_t *lbl_title;
static lv_obj_t *lbl_dots;
static lv_timer_t *dots_timer;
static int dots_count = 0;

/* Callback de la animación de brillo: recorre 0 -> 100 en 800ms */
static void brightness_anim_cb(void *obj, int32_t value)
{
    bsp_display_set_brightness((uint8_t)value);
}

/* Anima "Iniciando" -> "Iniciando." -> "Iniciando.." -> "Iniciando..." en loop */
static void dots_timer_cb(lv_timer_t *timer)
{
    char buf[32];
    dots_count = (dots_count + 1) % 4;
    snprintf(buf, sizeof(buf), "Iniciando%.*s", dots_count, "...");
    lv_label_set_text(lbl_dots, buf);
}

/* Tocar en cualquier parte de la pantalla navega a Home */
static void splash_touch_cb(lv_event_t *e)
{
    ui_screens_navigate(SCREEN_HOME);
}

void scr_splash_prepare(void)
{
    ui_scrSplash = lv_obj_create(NULL);

    lbl_title = lv_label_create(ui_scrSplash);
    lv_label_set_text(lbl_title, "Mi App LVGL");
    lv_obj_align(lbl_title, LV_ALIGN_CENTER, 0, -20);

    lbl_dots = lv_label_create(ui_scrSplash);
    lv_label_set_text(lbl_dots, "Iniciando");
    lv_obj_align(lbl_dots, LV_ALIGN_CENTER, 0, 20);

    /* Capturar el toque en toda la pantalla */
    lv_obj_add_flag(ui_scrSplash, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui_scrSplash, splash_touch_cb, LV_EVENT_CLICKED, NULL);
}

void scr_splash_init(void)
{
    ESP_LOGD(TAG, "init");

    dots_count = 0;
    dots_timer = lv_timer_create(dots_timer_cb, 400, NULL);

    /* Fade-in de retroiluminación 0 -> 100 en 800ms */
    static lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, ui_scrSplash);
    lv_anim_set_values(&a, 0, 100);
    lv_anim_set_time(&a, 800);
    lv_anim_set_exec_cb(&a, brightness_anim_cb);
    lv_anim_start(&a);
}

void scr_splash_uninit(void)
{
    if (dots_timer) {
        lv_timer_del(dots_timer);
        dots_timer = NULL;
    }
}

void scr_splash_step(void)
{
    /* No necesitamos lógica por tick acá */
}