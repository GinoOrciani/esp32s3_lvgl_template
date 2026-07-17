#include "screens.h"
#include "scr_home.h"
#include "scr_system.h"
#include "scr_settings.h"
#include "ui_navbar.h"
#include "esp_log.h"

static const char *TAG = "screens";

static const screen_config_t screen_configs[SCREEN_MAX] = {
    [SCREEN_HOME]     = SCREEN_REGISTER("Home",     ui_scrHome,     home),
    [SCREEN_SYSTEM]   = SCREEN_REGISTER("Sistema",  ui_scrSystem,   system),
    [SCREEN_SETTINGS] = SCREEN_REGISTER("Ajustes",  ui_scrSettings, settings),
};

static ui_screens_t s_active_screen = SCREEN_MAX;

/* ------------------------------------------------------------------ */

/* Ignora el gesto si el usuario está haciendo scroll dentro de un widget */
static void gesture_event_cb(lv_event_t *e)
{
    lv_indev_t *indev = lv_indev_get_act();
    if (!indev) return;

    lv_dir_t dir = lv_indev_get_gesture_dir(indev);

    if (dir == LV_DIR_LEFT) {
        ui_screens_navigate_relative(+1);
    } else if (dir == LV_DIR_RIGHT) {
        ui_screens_navigate_relative(-1);
    }
}

void ui_screens_prepare(void)
{
    ui_navbar_init();   /* crear la barra una sola vez, antes de las pantallas */

    for (int i = 0; i < SCREEN_MAX; i++) {
        if (screen_configs[i].prepare) {
            screen_configs[i].prepare();
        }
        if (screen_configs[i].screen_obj && *screen_configs[i].screen_obj) {
            lv_obj_add_event_cb(*screen_configs[i].screen_obj, gesture_event_cb, LV_EVENT_GESTURE, NULL);
        }
    }
}

ui_screens_t ui_screens_get_current(void)
{
    lv_obj_t *active = lv_scr_act();
    for (int i = 0; i < SCREEN_MAX; i++) {
        if (screen_configs[i].screen_obj && *screen_configs[i].screen_obj == active) {
            return (ui_screens_t)i;
        }
    }
    return SCREEN_MAX;
}

void ui_screens_navigate(ui_screens_t screen)
{
    if (screen >= SCREEN_MAX) return;
    const screen_config_t *cfg = &screen_configs[screen];
    if (cfg->screen_obj && *cfg->screen_obj) {
        lv_disp_load_scr(*cfg->screen_obj);
    }
}

void ui_screens_on_activity(void)
{
    lv_disp_trig_activity(lv_disp_get_default());
}

void ui_screens_step(void)
{
    ui_screens_t current = ui_screens_get_current();

    if (current != s_active_screen) {
        if (s_active_screen < SCREEN_MAX && screen_configs[s_active_screen].uninit) {
            screen_configs[s_active_screen].uninit();
        }
        if (current < SCREEN_MAX) {
            ESP_LOGD(TAG, "→ %s", screen_configs[current].name);
            if (screen_configs[current].init) {
                screen_configs[current].init();
            }
        }
        s_active_screen = current;
    }

    if (current < SCREEN_MAX && screen_configs[current].step) {
        screen_configs[current].step();
    }
}

/* Navegar a la pantalla adyacente en un swipe: HOME <-> SYSTEM <-> SETTINGS */
void ui_screens_navigate_relative(int direction)
{
    ui_screens_t current = ui_screens_get_current();
    if (current >= SCREEN_MAX) current = SCREEN_HOME;

    int next = (int)current + direction;
    if (next < 0) next = SCREEN_MAX - 1;
    if (next >= SCREEN_MAX) next = 0;

    ui_screens_navigate((ui_screens_t)next);
}