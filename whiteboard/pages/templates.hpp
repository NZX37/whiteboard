#pragma once

#include <lvgl.h>

inline lv_obj_t *create_templates() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  lv_obj_set_style_pad_all(screen, 1, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(screen, 1, LV_PART_MAIN);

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
    &cal,
    "Calendar",
    &lv_font_montserrat_20,
    page::cal
  );

  make_btn(
    screen,
    1,
    0,
    &list,
    "Homework list",
    &lv_font_montserrat_20,
    page::hw
  );

  make_btn(
    screen,
    0,
    1,
    &type,
    "Text",
    &lv_font_montserrat_20,
    page::text
  );

  make_btn(
    screen,
    1,
    1,
    &shapes,
    "Shapes",
    &lv_font_montserrat_20,
    page::shapes
  );

  lv_obj_t *back = make_back_btn(
    screen,
    32,
    32,
    &undo,
    page::draw
  );

  lv_obj_add_flag(back, LV_OBJ_FLAG_IGNORE_LAYOUT);
  lv_obj_align(back, LV_ALIGN_TOP_LEFT, 2, 2);

  return screen;
}