#pragma once

#include <lvgl.h>

inline lv_obj_t *create_home() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  static const char *icons[] = {
    LV_SYMBOL_IMAGE,
    LV_SYMBOL_EDIT,
    LV_SYMBOL_SETTINGS,
    LV_SYMBOL_LIST
  };

  static const char *labels[] = {
    "Erase",
    "Draw",
    "Manual",
    "Settings"
  };

  lv_obj_set_style_pad_all(screen, 8, 0);
  lv_obj_set_style_pad_gap(screen, 8, 0);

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

  for (int i = 0; i < 4; i++) {
    lv_obj_t *btn = lv_button_create(screen);

    lv_obj_set_grid_cell(
      btn,
      LV_GRID_ALIGN_STRETCH, i % 2, 1,
      LV_GRID_ALIGN_STRETCH, i / 2, 1
    );

    lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(
      btn,
      LV_FLEX_ALIGN_CENTER,
      LV_FLEX_ALIGN_CENTER,
      LV_FLEX_ALIGN_CENTER
    );

    lv_obj_t *icon = lv_label_create(btn);
    lv_label_set_text(icon, icons[i]);
    lv_obj_set_style_text_font(
      icon,
      &lv_font_montserrat_32,
      0
    );

    lv_obj_t *label = lv_label_create(btn);
    lv_label_set_text(label, labels[i]);
    lv_obj_set_style_text_font(
      label,
      &lv_font_montserrat_20,
      0
    );
  }

  return screen;
}