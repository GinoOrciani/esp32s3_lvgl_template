#ifndef __BSP_BUTTON_H__
#define __BSP_BUTTON_H__

/* GPIO del botón físico de usuario. Ajustar si difiere en tu placa
 * (ej. algunas revisiones usan el mismo pin que BOOT). */
#define BSP_PIN_BUTTON   GPIO_NUM_0

#ifdef __cplusplus
extern "C" {
#endif

/* Inicializa el botón físico y registra el callback dado para
 * el evento de click simple (BUTTON_SINGLE_CLICK del componente
 * espressif/button). */
void bsp_button_init(void (*on_click_cb)(void));

#ifdef __cplusplus
}
#endif

#endif