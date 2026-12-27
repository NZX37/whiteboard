#pragma once

#include <lvgl.h>
// #include "navigation.hpp"

// File: pages/manual.hpp
// Function: make_control_btn
// Scope: global

inline lv_obj_t *create_manual() {
  lv_obj_t *screen = lv_obj_create(nullptr);
  set_bg_color_to_black(screen);

  lv_obj_set_style_pad_all(screen, 0, 0);
  lv_obj_set_style_border_width(screen, 0, 0);

  // Back button
  lv_obj_t *back = make_control_btn(
    screen, 12, 12, 72, 24, "Back"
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

  // Title
  lv_obj_t *title = lv_label_create(screen);
  lv_label_set_text(title, "Manual Control");
  lv_obj_set_style_text_font(title, &lv_font_montserrat_16, 0);
  lv_obj_set_pos(title, 96, 14);

  // D-pad
  make_control_btn(screen, 68, 56, 52, 52, LV_SYMBOL_UP);
  make_control_btn(screen, 12, 112, 52, 52, &rotateccw);
  lv_obj_t *right_btn = make_control_btn(screen, 124, 112, 52, 52, &rotateccw);
  make_control_btn(screen, 68, 168, 52, 52, LV_SYMBOL_DOWN);

  lv_obj_t *img = lv_obj_get_child(right_btn, 0);
  lv_image_set_scale_x(img, -40);

  // Marker
  lv_obj_t *marker = lv_label_create(screen);
  lv_label_set_text(marker, LV_SYMBOL_EDIT " Marker");
  lv_obj_set_style_text_font(marker, &lv_font_montserrat_16, 0);
  lv_obj_set_pos(marker, 188, 57);

  make_control_btn(screen, 188, 86, 56, 44, LV_SYMBOL_UP);
  make_control_btn(screen, 252, 86, 56, 44, LV_SYMBOL_DOWN);

  // Duster
  lv_obj_t *duster_icon = make_icon(screen, &eraser, 24);
  lv_obj_set_pos(duster_icon, 188, 148);

  lv_obj_t *duster = lv_label_create(screen);
  lv_label_set_text(duster, "Duster");
  lv_obj_set_style_text_font(duster, &lv_font_montserrat_16, 0);
  lv_obj_set_pos(duster, 210, 148);

  make_control_btn(screen, 188, 176, 56, 44, LV_SYMBOL_UP);
  make_control_btn(screen, 252, 176, 56, 44, LV_SYMBOL_DOWN);

  return screen;
}