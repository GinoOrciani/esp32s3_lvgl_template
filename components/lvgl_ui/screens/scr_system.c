#include "scr_system.h"
#include "screens.h"
#include "ui_navbar.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_idf_version.h"

static const char *TAG = "scr_system";

lv_obj_t *ui_scrSystem = NULL;

static lv_obj_t *lbl_cpu_freq;
static lv_obj_t *lbl_heap_free;
static lv_obj_t *lbl_heap_min;
static lv_obj_t *lbl_idf_version;
static lv_obj_t *lbl_chip_model;
static lv_obj_t *lbl_flash_size;
static lv_timer_t *refresh_timer;

/* Minimo de heap llevado por software desde el ultimo reset del usuario.
 * esp_get_minimum_free_heap_size() es un minimo historico desde el boot y
 * no se puede resetear sin reiniciar el chip, por eso lo trackeamos nosotros. */
static uint32_t s_tracked_heap_min = UINT32_MAX;

static void refresh_values(void)
{
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    lv_label_set_text_fmt(lbl_cpu_freq, "CPU: %d cores", chip_info.cores);

    uint32_t free_heap = esp_get_free_heap_size();
    if (free_heap < s_tracked_heap_min) {
        s_tracked_heap_min = free_heap;
    }
    lv_label_set_text_fmt(lbl_heap_free, "Heap libre: %lu bytes", (unsigned long)free_heap);
    lv_label_set_text_fmt(lbl_heap_min, "Heap minimo: %lu bytes", (unsigned long)s_tracked_heap_min);

    lv_label_set_text(lbl_idf_version, "IDF: " IDF_VER);

    const char *model_name = (chip_info.model == CHIP_ESP32S3) ? "ESP32-S3" : "Desconocido";
    lv_label_set_text_fmt(lbl_chip_model, "Chip: %s rev %d", model_name, chip_info.revision);

    uint32_t flash_size = 0;
    esp_flash_get_size(NULL, &flash_size);
    lv_label_set_text_fmt(lbl_flash_size, "Flash: %lu MB", (unsigned long)(flash_size / (1024 * 1024)));
}

static void refresh_timer_cb(lv_timer_t *timer)
{
    refresh_values();
}

void scr_system_prepare(void)
{
    ui_scrSystem = lv_obj_create(NULL);
    lv_obj_set_flex_flow(ui_scrSystem, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(ui_scrSystem, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lbl_cpu_freq    = lv_label_create(ui_scrSystem);
    lbl_heap_free   = lv_label_create(ui_scrSystem);
    lbl_heap_min    = lv_label_create(ui_scrSystem);
    lbl_idf_version = lv_label_create(ui_scrSystem);
    lbl_chip_model  = lv_label_create(ui_scrSystem);
    lbl_flash_size  = lv_label_create(ui_scrSystem);
}

void scr_system_init(void)
{
    ESP_LOGD(TAG, "init");

    ui_navbar_attach(ui_scrSystem);
    ui_navbar_set_active(SCREEN_SYSTEM);

    if (s_tracked_heap_min == UINT32_MAX) {
        s_tracked_heap_min = esp_get_free_heap_size();
    }

    refresh_values();
    refresh_timer = lv_timer_create(refresh_timer_cb, 1000, NULL);
}

void scr_system_uninit(void)
{
    if (refresh_timer) {
        lv_timer_del(refresh_timer);
        refresh_timer = NULL;
    }
}

void scr_system_step(void)
{
}

void scr_system_reset_heap_min(void)
{
    s_tracked_heap_min = esp_get_free_heap_size();
    ESP_LOGD(TAG, "heap min tracker reset to %lu", (unsigned long)s_tracked_heap_min);
    refresh_values();
}