#include "lvgl_ui.h"
#include "screens.h"
#include "screens_update.h"
#include "screens_timeout.h"
#include "bsp_button.h"

#define UI_STEP_PERIOD_MS 20

static void ui_step_timer_cb(lv_timer_t *timer)
{
    (void)timer;
    ui_screens_step();
    ui_update_screens();
    disp_timeout_step();
}

/* Callback del botón físico — corre en el contexto de la tarea del
 * componente button, NO en el contexto LVGL. Por eso encolamos el
 * comando en vez de tocar la UI directamente. */
static void on_physical_button_click(void)
{
    ui_update_cmd(UI_UPDATE_BUTTON_PRESS, NULL);
}

void lvgl_ui_start(void)
{
    ui_update_init();
    disp_timeout_init(TIMEOUT_NEVER, TIMEOUT_NEVER);

    ui_screens_prepare();
    ui_screens_navigate(SCREEN_HOME);

    bsp_button_init(on_physical_button_click);

    lv_timer_create(ui_step_timer_cb, UI_STEP_PERIOD_MS, NULL);
}