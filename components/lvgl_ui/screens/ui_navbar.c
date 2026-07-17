#include "ui_navbar.h"

static lv_obj_t *navbar;
static lv_obj_t *btn_home;
static lv_obj_t *btn_system;
static lv_obj_t *btn_settings;

static void navbar_click_cb(lv_event_t *e)
{
    ui_screens_t target = (ui_screens_t)(uintptr_t)lv_event_get_user_data(e);
    ui_screens_navigate(target);
}

static lv_obj_t *make_button(const char *label_text, ui_screens_t target)
{
    lv_obj_t *btn = lv_btn_create(navbar);
    lv_obj_set_flex_grow(btn, 1);
    lv_obj_add_event_cb(btn, navbar_click_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)target);

    lv_obj_t *lbl = lv_label_create(btn);
    lv_label_set_text(lbl, label_text);
    lv_obj_center(lbl);

    return btn;
}

void ui_navbar_init(void)
{
    /* La navbar se crea sin padre (huérfana) para poder moverla entre pantallas */
    navbar = lv_obj_create(NULL);
    lv_obj_remove_style_all(navbar);
    lv_obj_set_size(navbar, LV_PCT(100), 40);
    lv_obj_set_flex_flow(navbar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(navbar, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    btn_home     = make_button("Home", SCREEN_HOME);
    btn_system   = make_button("Sistema", SCREEN_SYSTEM);
    btn_settings = make_button("Ajustes", SCREEN_SETTINGS);
}

void ui_navbar_attach(lv_obj_t *parent)
{
    lv_obj_set_parent(navbar, parent);
    lv_obj_align(navbar, LV_ALIGN_BOTTOM_MID, 0, 0);
}

void ui_navbar_set_active(ui_screens_t screen)
{
    lv_obj_t *buttons[] = { btn_home, btn_system, btn_settings };
    ui_screens_t targets[] = { SCREEN_HOME, SCREEN_SYSTEM, SCREEN_SETTINGS };

    for (int i = 0; i < 3; i++) {
        if (targets[i] == screen) {
            lv_obj_add_state(buttons[i], LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(buttons[i], LV_STATE_CHECKED);
        }
    }
}