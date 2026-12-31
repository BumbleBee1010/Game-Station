#include <Arduino.h>
#include <lvgl.h>
#include <Arduino_GFX_Library.h>
#include "ui.h"

#define GFX_BL 2

Arduino_ESP32RGBPanel *rgbpanel = new Arduino_ESP32RGBPanel(
    40, 41, 39, 42,
    45, 48, 47, 21, 14,
    5, 6, 7, 15, 16, 4,
    8, 3, 46, 9, 1,
    0, 8, 4, 8,
    0, 8, 4, 8,
    1, 14000000
);

Arduino_RGB_Display *gfx = new Arduino_RGB_Display(
    800, 480, rgbpanel, 0, true
);

static uint32_t screenWidth = 800;
static uint32_t screenHeight = 480;
static lv_display_t *disp;
static lv_color_t *disp_draw_buf;

void my_disp_flush(lv_display_t *display, const lv_area_t *area, uint8_t *px_map) {
    uint32_t w = lv_area_get_width(area);
    uint32_t h = lv_area_get_height(area);
    gfx->draw16bitRGBBitmap(area->x1, area->y1, (uint16_t *)px_map, w, h);
    lv_display_flush_ready(display);
}

uint32_t my_tick_get_cb(void) {
    return millis();
}

void setup() {
    Serial.begin(115200);
    delay(300);
    Serial.printf("PSRAM Size: %d bytes\n", ESP.getPsramSize());

    pinMode(GFX_BL, OUTPUT);
    digitalWrite(GFX_BL, HIGH);

    if (!gfx->begin()) {
        Serial.println("gfx->begin() failed!");
    }
    gfx->fillScreen(RGB565_BLACK);

    lv_init();
    lv_tick_set_cb(my_tick_get_cb);

    size_t buf_size = screenWidth * 40 * sizeof(lv_color_t);
    disp_draw_buf = (lv_color_t *)heap_caps_malloc(buf_size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!disp_draw_buf) {
        disp_draw_buf = (lv_color_t *)malloc(buf_size);
    }

    disp = lv_display_create(screenWidth, screenHeight);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, disp_draw_buf, NULL, buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);

    ui_init();
    Serial.println("UI Ready!");
}

void loop() {
    lv_timer_handler();
    delay(5);
}
