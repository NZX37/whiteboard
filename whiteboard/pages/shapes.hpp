#pragma once

#include <lvgl.h>
#include "../geometry/geometry.hpp"

inline lv_obj_t *create_shapes() {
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

  lv_obj_t *circle_btn = make_btn(
    screen,
    0,
    0,
    &circle,
    "Circle",
    &lv_font_montserrat_20,
    page::scale
  );
  
  lv_obj_add_event_cb(
    circle_btn,
    [](lv_event_t *event) {
      state.pending_drawing = {
        geometry::make_circle({0.0f, 0.0f}, 50)
      };
    },
    LV_EVENT_PRESSED,
    nullptr
  );

  lv_obj_t *hexagon_btn = make_btn(
    screen,
    1,
    0,
    &hexagon,
    "Hexagon",
    &lv_font_montserrat_20,
    page::scale
  );
  
  lv_obj_add_event_cb(
    hexagon_btn,
    [](lv_event_t *event) {
      state.pending_drawing = {
        geometry::make_hexagon({0.0f, 0.0f})
      };
    },
    LV_EVENT_PRESSED,
    nullptr
  );

  make_btn(
    screen,
    0,
    1,
    &parallelo,
    "Parallelogram",
    &lv_font_montserrat_20,
    page::parallelo
  );

  make_btn(
    screen,
    1,
    1,
    &triangle,
    "Triangle",
    &lv_font_montserrat_20,
    page::triangle
  );

  lv_obj_t *back = make_back_btn(
    screen,
    32,
    32,
    &undo,
    page::templates
  );

  lv_obj_add_flag(back, LV_OBJ_FLAG_IGNORE_LAYOUT);
  lv_obj_align(back, LV_ALIGN_TOP_LEFT, 2, 2);

  return screen;
}