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

static void my_touch_read(
  lv_indev_t *indev,
  lv_indev_data_t *data
) {
  int32_t x, y;

  if (lcd.getTouch(&x, &y)) {
    // Serial.printf("Touch: x=%ld, y=%ld\n", (long)x, (long)y);
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = 319 - x;
    data->point.y = y;
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Loading home1");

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

  lv_indev_t *indev = lv_indev_create();

  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touch_read);

  Serial.println("Loading home");
  show_page(page::home);
  Serial.println("Setup done");
}

// #include "debug/heap.hpp"

void loop() {
  lv_timer_handler();

  static unsigned long last_print = 0;
  if (millis() - last_print >= 1000) {
    last_print = millis();
    Serial.printf(
      "Free heap: %u\n"
      "Minimum free heap: %u\n"
      "Largest free block: %u\n\n",
      ESP.getFreeHeap(),
      ESP.getMinFreeHeap(),
      ESP.getMaxAllocHeap()
    );
    // print_lvgl_memory();
  }

  delay(5);
}
