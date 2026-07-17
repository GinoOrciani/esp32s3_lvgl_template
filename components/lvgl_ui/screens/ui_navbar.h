#ifndef __UI_NAVBAR_H__
#define __UI_NAVBAR_H__

#include "lvgl.h"
#include "screens.h"

/* Crea la barra de navegación una sola vez y la deja lista para insertar
 * en cualquier pantalla con ui_navbar_attach(). */
void ui_navbar_init(void);

/* Agrega la barra (ya creada) como hijo de la pantalla indicada, anclada abajo. */
void ui_navbar_attach(lv_obj_t *parent);

/* Actualiza qué ícono aparece resaltado según la pantalla activa. */
void ui_navbar_set_active(ui_screens_t screen);

#endif