#include <lvgl.h>
#include "lgfx_config.hpp"
#include "navigation.hpp"

constexpr int TFT_HOR_RES = 320;
constexpr int TFT_VER_RES = 240;

constexpr size_t DRAW_BUF_SIZE = TFT_HOR_RES * 20 * sizeof(lv_color_t);

static uint32_t draw_buf[DRAW_BUF_SIZE / 4];

static lv_display_t *disp;

// LVGL tick
static uint32_t my_tick() {
  return millis();
}

// Display flush
static void my_disp_flush(
  lv_display_t *disp,
  const lv_area_t *area,
  uint8_t *px_map
) {
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;

  lcd.pushImage(
    area->x1,
    area->y1,
    w,
    h,
    (lgfx::rgb565_t *)px_map
  );

  lv_display_flush_ready(disp);
}

void setup() {
  Serial.begin(115200);

  // Initialise display
  lcd.init();
  lcd.setRotation(1);

  // Initialise LVGL
  lv_init();
  lv_tick_set_cb(my_tick);

  // Create LVGL display
  disp = lv_display_create(
    TFT_HOR_RES,
    TFT_VER_RES
  );

  lv_display_set_flush_cb(disp, my_disp_flush);

  lv_display_set_buffers(
    disp,
    draw_buf,
    nullptr,
    sizeof(draw_buf),
    LV_DISPLAY_RENDER_MODE_PARTIAL
  );

  lv_obj_t *screen = lv_screen_active();

  // set bg color to black
  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);

  lv_obj_set_style_text_color(screen, lv_color_white(), 0);

  show_page(page::home);

  Serial.println("Setup done");
}

void loop() {
  lv_timer_handler();
  delay(5);
}
