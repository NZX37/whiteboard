#pragma once

#include <lvgl.h>

inline lv_obj_t *create_manual() {
  lv_obj_t *screen = lv_obj_create(nullptr);
  set_bg_color_to_black(screen);

  lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(screen, 0, LV_PART_MAIN);

  // Outer grid: header + controls
  static int32_t cols[] = {
    180, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST
  };

  static int32_t rows[] = {
    44, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST
  };

  lv_obj_set_layout(screen, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(screen, cols, rows);

  // Header
  lv_obj_t *header = lv_obj_create(screen);
  set_bg_color_to_black(header);
  lv_obj_set_style_pad_all(header, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(header, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(header, 0, LV_PART_MAIN);

  static int32_t header_cols[] = {
    84, LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST
  };

  static int32_t header_rows[] = {
    LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST
  };

  lv_obj_set_layout(header, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(header, header_cols, header_rows);

  lv_obj_set_grid_cell(
    header,
    LV_GRID_ALIGN_STRETCH, 0, 2,
    LV_GRID_ALIGN_STRETCH, 0, 1
  );

  lv_obj_t *back = make_control_btn(
    header, 72, 24, "Back"
  );

  lv_obj_set_style_text_font(
    lv_obj_get_child(back, 0),
    &lv_font_montserrat_16,
    LV_PART_MAIN
  );

  lv_obj_add_event_cb(
    back,
    [](lv_event_t *e) {
      show_page(page::home);
    },
    LV_EVENT_CLICKED,
    nullptr
  );

  lv_obj_set_grid_cell(
    back,
    LV_GRID_ALIGN_CENTER, 0, 1,
    LV_GRID_ALIGN_CENTER, 0, 1
  );

  lv_obj_t *title = lv_label_create(header);
  lv_label_set_text(title, "Manual Control");
  lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);

  lv_obj_set_grid_cell(
    title,
    LV_GRID_ALIGN_START, 1, 1,
    LV_GRID_ALIGN_CENTER, 0, 1
  );

  // Left: 3x3 D-pad grid
  lv_obj_t *dpad = lv_obj_create(screen);
  set_bg_color_to_black(dpad);
  lv_obj_set_style_pad_all(dpad, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(dpad, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(dpad, 0, LV_PART_MAIN);

  static int32_t dpad_cols[] = {
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  static int32_t dpad_rows[] = {
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  lv_obj_set_layout(dpad, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(dpad, dpad_cols, dpad_rows);

  lv_obj_set_grid_cell(
    dpad,
    LV_GRID_ALIGN_STRETCH, 0, 1,
    LV_GRID_ALIGN_STRETCH, 1, 1
  );

  // Up
  lv_obj_t *up = make_control_btn(
    dpad, 52, 52, LV_SYMBOL_UP
  );

  lv_obj_set_grid_cell(
    up, LV_GRID_ALIGN_CENTER, 1, 1,
    LV_GRID_ALIGN_CENTER, 0, 1
  );

  // Left
  lv_obj_t *left = make_control_btn(
    dpad, 52, 52, &rotateccw
  );

  lv_obj_set_grid_cell(
    left, LV_GRID_ALIGN_CENTER, 0, 1,
    LV_GRID_ALIGN_CENTER, 1, 1
  );

  // Right
  lv_obj_t *right = make_control_btn(
    dpad, 52, 52, &rotatecw
  );

  lv_obj_set_grid_cell(
    right, LV_GRID_ALIGN_CENTER, 2, 1,
    LV_GRID_ALIGN_CENTER, 1, 1
  );

  // Down
  lv_obj_t *down = make_control_btn(
    dpad, 52, 52, LV_SYMBOL_DOWN
  );

  lv_obj_set_grid_cell(
    down, LV_GRID_ALIGN_CENTER, 1, 1,
    LV_GRID_ALIGN_CENTER, 2, 1
  );

  // Right: Marker and Duster
  lv_obj_t *panel = lv_obj_create(screen);
  set_bg_color_to_black(panel);
  lv_obj_set_style_pad_all(panel, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(panel, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(panel, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_row(panel, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_column(panel, 0, LV_PART_MAIN);

  static int32_t panel_cols[] = {
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  static int32_t panel_rows[] = {
    28, LV_GRID_FR(1),
    28, LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  lv_obj_set_layout(panel, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(panel, panel_cols, panel_rows);

  lv_obj_set_grid_cell(
    panel,
    LV_GRID_ALIGN_STRETCH, 1, 1,
    LV_GRID_ALIGN_STRETCH, 1, 1
  );

  // Marker title
  lv_obj_t *marker = lv_label_create(panel);
  lv_label_set_text(marker, LV_SYMBOL_EDIT " Marker");
  lv_obj_set_style_text_font(marker, &lv_font_montserrat_16, LV_PART_MAIN);

  lv_obj_set_grid_cell(
    marker,
    LV_GRID_ALIGN_START, 0, 2,
    LV_GRID_ALIGN_CENTER, 0, 1
  );

  // Marker controls
  lv_obj_t *marker_up = make_control_btn(
    panel, 56, 44, LV_SYMBOL_UP
  );

  lv_obj_set_grid_cell(
    marker_up, LV_GRID_ALIGN_CENTER, 0, 1,
    LV_GRID_ALIGN_CENTER, 1, 1
  );

  lv_obj_t *marker_down = make_control_btn(
    panel, 56, 44, LV_SYMBOL_DOWN
  );

  lv_obj_set_grid_cell(
    marker_down, LV_GRID_ALIGN_CENTER, 1, 1,
    LV_GRID_ALIGN_CENTER, 1, 1
  );

  lv_obj_t *duster_row = lv_obj_create(panel);
  set_bg_color_to_black(duster_row);

  lv_obj_set_style_pad_all(duster_row, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(duster_row, 0, LV_PART_MAIN);
  lv_obj_set_layout(duster_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(duster_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    duster_row,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *duster_icon = make_icon(duster_row, &eraser, 24);

  lv_obj_t *duster = lv_label_create(duster_row);
  lv_label_set_text(duster, "Duster");
  lv_obj_set_style_text_font(duster, &lv_font_montserrat_16, LV_PART_MAIN);

  lv_obj_set_grid_cell(
    duster_row,
    LV_GRID_ALIGN_STRETCH, 0, 2,
    LV_GRID_ALIGN_STRETCH, 2, 1
  );

  // Duster controls
  lv_obj_t *duster_up = make_control_btn(
    panel, 56, 44, LV_SYMBOL_UP
  );

  lv_obj_set_grid_cell(
    duster_up, LV_GRID_ALIGN_CENTER, 0, 1,
    LV_GRID_ALIGN_CENTER, 3, 1
  );

  lv_obj_t *duster_down = make_control_btn(
    panel, 56, 44, LV_SYMBOL_DOWN
  );

  lv_obj_set_grid_cell(
    duster_down, LV_GRID_ALIGN_CENTER, 1, 1,
    LV_GRID_ALIGN_CENTER, 3, 1
  );

  return screen;
}