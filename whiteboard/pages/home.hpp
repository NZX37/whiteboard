#pragma once

#include <lvgl.h>

void make_btn(
  lv_obj_t *screen, 
  int pos_x, 
  int pos_y, 
  const lv_image_dsc_t *pic, 
  const char *label_text, 
  const lv_font_t *font
) {
  lv_obj_t *btn = lv_button_create(screen);

  set_bg_color_to_black(btn);
  lv_obj_set_style_radius(btn, 0, 0);

  lv_obj_set_grid_cell(
    btn,
    LV_GRID_ALIGN_STRETCH, pos_x, 1,
    LV_GRID_ALIGN_STRETCH, pos_y, 1
  );

  lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    btn,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *icon = lv_image_create(btn);
  lv_image_set_src(icon, pic);
  lv_image_set_scale(icon, 80);
  lv_obj_set_size(icon, 80, 80);
  lv_obj_set_style_image_recolor(icon, lv_color_white(), 0);
  lv_obj_set_style_image_recolor_opa(icon, LV_OPA_COVER, 0);

  lv_obj_t *label = lv_label_create(btn);
  lv_label_set_text(label, label_text);
  lv_obj_set_style_text_font(
    label,
    font,
    0
  );
}

inline lv_obj_t *create_home() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  lv_obj_set_style_pad_all(screen, 1, 0);
  lv_obj_set_style_pad_gap(screen, 1, 0);

  lv_obj_set_layout(screen, LV_LAYOUT_GRID);

  static int32_t col_dsc[] = {
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  static int32_t row_dsc[] = {
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  lv_obj_set_grid_dsc_array(screen, col_dsc, row_dsc);

  make_btn(
    screen,
    0,
    0,
    &eraser,
    "Erase",
    &lv_font_montserrat_20
  );

  make_btn(
    screen,
    1,
    0,
    &pencil,
    "Draw",
    &lv_font_montserrat_20
  );

  make_btn(
    screen,
    0,
    1,
    &dpad,
    "Manual Control",
    &lv_font_montserrat_18
  );

  lv_obj_t *bottom_right_panel = lv_obj_create(screen);
  lv_obj_set_style_radius(bottom_right_panel, 0, 0);
  lv_obj_set_style_border_width(bottom_right_panel, 0, 0);
  lv_obj_set_style_radius(bottom_right_panel, 0, 0);
  lv_obj_set_grid_cell(
    bottom_right_panel,
    LV_GRID_ALIGN_STRETCH, 1, 1,
    LV_GRID_ALIGN_STRETCH, 1, 1
  );

  set_bg_color_to_black(bottom_right_panel);

  lv_obj_t *label = lv_label_create(bottom_right_panel);
  lv_label_set_text(label, "Current DNE Color:");
  lv_obj_set_style_text_font(
    label,
    &lv_font_montserrat_16,
    0
  );
  // lv_obj_set_style_text_color(label, lv_color_white(), 0);
  // lv_obj_set_pos(label, 8, 8);

  lv_obj_t *color = lv_obj_create(bottom_right_panel);
  lv_obj_set_size(color, 108, 47);
  // lv_obj_set_pos(color, 26, 34);
  lv_obj_set_style_bg_color(color, lv_color_hex(0xE52B2B), 0);
  lv_obj_set_style_bg_opa(color, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(color, 0, 0);
  // lv_obj_set_style_radius(color, 0, 0);

  lv_obj_t *btn = lv_button_create(bottom_right_panel);
  set_bg_color_to_black(btn);
  lv_obj_set_style_border_width(btn, 1, 0);
  lv_obj_set_style_border_color(btn, lv_color_white(), 0);
  // lv_obj_set_size(btn, 54, 24);
  // lv_obj_set_pos(btn, 53, 88);

  lv_obj_t *btn_label = lv_label_create(btn);
  lv_label_set_text(btn_label, "Change");

  // lv_obj_center(btn_label);

  lv_obj_set_flex_flow(bottom_right_panel, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    bottom_right_panel,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );
  lv_obj_set_style_pad_all(bottom_right_panel, 4, 0);
  lv_obj_set_style_pad_row(bottom_right_panel, 4, 0);

  return screen;
}