#pragma once

#include <lvgl.h>
// #include "navigation.hpp"

inline lv_obj_t *create_manual() {
  lv_obj_t *screen = lv_obj_create(nullptr);
  set_bg_color_to_black(screen);

  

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