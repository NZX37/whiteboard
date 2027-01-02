#pragma once

#include <lvgl.h>

inline lv_obj_t *create_erase() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  set_bg_color_to_black(screen);
  lv_obj_set_style_pad_all(screen, 12, LV_PART_MAIN);
  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);

  lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    screen,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Leave button
  lv_obj_t *leave_btn = make_back_btn_with_popup(
    screen,
    64,
    24,
    "Leave",
    page::home
  );

  // Main content
  lv_obj_t *content = lv_obj_create(screen);
  set_bg_color_to_black(content);
  lv_obj_set_width(content, LV_PCT(100));
  lv_obj_set_flex_grow(content, 1);

  lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, LV_PART_MAIN);
  lv_obj_set_style_border_width(content, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(content, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_row(content, 10, LV_PART_MAIN);

  lv_obj_set_flex_flow(content, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    content,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Erasing title
  lv_obj_t *title = lv_label_create(content);
  lv_label_set_text(title, "Erasing...");
  lv_obj_set_style_text_font(title, &lv_font_montserrat_48, LV_PART_MAIN);

  // Current DNE colour row
  lv_obj_t *colour_row = lv_obj_create(content);
  set_bg_color_to_black(colour_row);
  lv_obj_set_size(colour_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_opa(colour_row, LV_OPA_TRANSP, LV_PART_MAIN);
  lv_obj_set_style_border_width(colour_row, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(colour_row, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_column(colour_row, 10, LV_PART_MAIN);

  lv_obj_set_flex_flow(colour_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    colour_row,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *colour_label = lv_label_create(colour_row);
  lv_label_set_text(colour_label, "Current DNE Colour:");

  lv_obj_t *colour = lv_obj_create(colour_row);
  lv_obj_set_size(colour, 56, 24);
  lv_obj_set_style_bg_color(colour, state.dne_colour, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(colour, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_width(colour, 0, LV_PART_MAIN);

  // Change DNE colour button
  lv_obj_t *change_btn = make_control_btn(
    content,
    200,
    32,
    "Change DNE Colour"
  );

  lv_obj_set_style_text_font(
    lv_obj_get_child(change_btn, 0),
    &lv_font_montserrat_16,
    LV_PART_MAIN
  );

  lv_obj_add_event_cb(
    change_btn,
    [](lv_event_t *e) {
      show_page(page::settings);
    },
    LV_EVENT_CLICKED,
    nullptr
  );

  // Pause button
  lv_obj_t *pause_btn = make_control_btn(
    content,
    200,
    32,
    "Pause"
  );

  lv_obj_set_style_text_font(
    lv_obj_get_child(pause_btn, 0),
    &lv_font_montserrat_16,
    LV_PART_MAIN
  );

  return screen;
}