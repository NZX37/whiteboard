#pragma once

#include <lvgl.h>
// #include "navigation.hpp"

inline lv_obj_t *create_settings() {
  lv_obj_t *screen = lv_obj_create(nullptr);
  set_bg_color_to_black(screen);

  // Back button
  lv_obj_t *back = make_control_btn(
    screen, 72, 24, "Back"
  );
  lv_obj_set_style_text_font(
    lv_obj_get_child(back, 0),
    &lv_font_montserrat_16,
    0
  );
  lv_obj_add_event_cb(
    back,
    [](lv_event_t *e) {
      show_page(page::home);
    },
    LV_EVENT_CLICKED,
    nullptr
  );

  // lv_obj_t *btn = lv_button_create(screen);
  // lv_obj_center(btn);

  // lv_obj_t *label = lv_label_create(btn);
  // lv_label_set_text(label, "Draw");

  // lv_obj_add_event_cb(
  //   btn,
  //   [](lv_event_t *e) {
  //     show_page(page::draw);
  //   },
  //   LV_EVENT_CLICKED,
  //   nullptr
  // );

  return screen;
}