#pragma once

#include <lvgl.h>

/// the number of recent colours to show
constexpr int RECENT_NUM = 5;

/**
 * Stores all selectable colour options on a screen.
 *
 * @param choices Array of registered colour options.
 * @param count   Number of registered options.
 */
struct colour_selection {
  lv_obj_t *choices[RECENT_NUM + 1];
  lv_obj_t *current_swatch;
  int count = 0;
};

/**
 * Highlights the clicked colour option with a white border
 * and removes the border from all other options.
 *
 * @param e LVGL event containing the clicked object and user data.
 */
inline void select_colour(lv_event_t *e) {
  auto *selection = static_cast<colour_selection *>(lv_event_get_user_data(e));

  lv_obj_t *target = static_cast<lv_obj_t *>(lv_event_get_target(e));

  // Update the global DNE colour from the clicked swatch
  state.dne_colour = lv_obj_get_style_bg_color(target, LV_PART_MAIN);

  // Reflect it in the current-colour swatch
  if (selection->current_swatch != nullptr) {
    lv_obj_set_style_bg_color(selection->current_swatch, state.dne_colour, LV_PART_MAIN);
  }

  for (int i = 0; i < selection->count; i++) {
    lv_obj_set_style_border_color(
      selection->choices[i],
      lv_color_white(),
      LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
      selection->choices[i],
      selection->choices[i] == target ? 2 : 0,
      LV_PART_MAIN
    );
  }
}

/**
 * Frees the colour selection data when its screen is deleted.
 *
 * @param e LVGL deletion event.
 */
inline void delete_colour_selection(lv_event_t *e) {
  auto *selection = static_cast<colour_selection *>(
    lv_event_get_user_data(e)
  );

  delete selection;
}

/**
 * Saves the currently selected DNE colour and navigates back through
 * the navigation history stack, like the Back button.
 */
inline void confirm_colour_event(lv_event_t *e) {
  auto *selection = static_cast<colour_selection *>(lv_event_get_user_data(e));

  // Save the currently selected colour
  for (int i = 0; i < selection->count; i++) {
    if (lv_obj_get_style_border_width(selection->choices[i], LV_PART_MAIN) == 2) {
      state.dne_colour = lv_obj_get_style_bg_color(selection->choices[i], LV_PART_MAIN);
      break;
    }
  }

  // Navigate back through history
  if (nav_history_len > 0) {
    nav_history_len--;
  }
  if (nav_history_len > 0) {
    show_page(static_cast<page>(nav_history[nav_history_len - 1]));
  }
}

inline lv_obj_t *create_settings() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  lv_obj_set_style_bg_color(screen, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_pad_all(screen, 10, LV_PART_MAIN);
  lv_obj_set_style_pad_row(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_column(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);

  auto *selection = new colour_selection;
  lv_obj_add_event_cb(
    screen,
    delete_colour_selection,
    LV_EVENT_DELETE,
    selection
  );

  // Main grid
  static int32_t cols[] = {
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  static int32_t rows[] = {
    28,  // Back
    38,  // Current colour
    38,  // Sensor colour
    32,  // Recent colours label
    42,  // Recent colour swatches
    36,  // Confirm
    LV_GRID_TEMPLATE_LAST
  };

  lv_obj_set_layout(screen, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(screen, cols, rows);

  // Back button
  lv_obj_t *back = make_back_btn(
    screen, 64, 24, "Back", page::home
  );

  lv_obj_set_grid_cell(
    back,
    LV_GRID_ALIGN_START, 0, 1,
    LV_GRID_ALIGN_CENTER, 0, 1
  );

  // Current colour row
  lv_obj_t *current_row = lv_obj_create(screen);
  lv_obj_remove_style_all(current_row);
  lv_obj_set_size(current_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_layout(current_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(current_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    current_row,
    LV_FLEX_ALIGN_SPACE_BETWEEN,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *current_label = lv_label_create(current_row);
  lv_label_set_text(current_label, "Current Colour:");
  lv_obj_set_style_text_color(current_label, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_text_font(current_label, &lv_font_montserrat_16, LV_PART_MAIN);

  lv_obj_t *current_colour = lv_obj_create(current_row);
  lv_obj_set_size(current_colour, 88, 24);
  lv_obj_set_style_bg_color(current_colour, state.dne_colour, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(current_colour, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_width(current_colour, 0, LV_PART_MAIN);
  // lv_obj_set_style_radius(current_colour, 0, 0);

  lv_obj_set_grid_cell(
    current_row,
    LV_GRID_ALIGN_STRETCH, 0, 1,
    LV_GRID_ALIGN_CENTER, 1, 1
  );

  // Sensor colour row
  lv_obj_t *sensor_row = lv_obj_create(screen);
  lv_obj_remove_style_all(sensor_row);
  lv_obj_set_size(sensor_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_layout(sensor_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(sensor_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    sensor_row,
    LV_FLEX_ALIGN_SPACE_BETWEEN,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *sensor_label = lv_label_create(sensor_row);
  lv_label_set_text(sensor_label, "Set from sensor");
  lv_obj_set_style_text_color(sensor_label, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_text_font(sensor_label, &lv_font_montserrat_16, LV_PART_MAIN);

  lv_obj_t *sensor_colour = lv_obj_create(sensor_row);
  lv_obj_set_size(sensor_colour, 88, 24);
  lv_obj_set_style_bg_color(
    sensor_colour,
    lv_color_hex(0x347FDC),
    LV_PART_MAIN
  );
  lv_obj_set_style_bg_opa(sensor_colour, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_width(sensor_colour, 0, LV_PART_MAIN);
  // lv_obj_set_style_radius(sensor_colour, 0, 0);

  lv_obj_set_style_border_color(sensor_colour, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(sensor_colour, 0, LV_PART_MAIN);

  selection->choices[selection->count++] = sensor_colour;

  lv_obj_add_event_cb(
    sensor_colour,
    select_colour,
    LV_EVENT_CLICKED,
    selection
  );

  selection->current_swatch = current_colour;

  lv_obj_set_grid_cell(
    sensor_row,
    LV_GRID_ALIGN_STRETCH, 0, 1,
    LV_GRID_ALIGN_CENTER, 2, 1
  );

  // Recent colours label
  lv_obj_t *recent_label = lv_label_create(screen);
  lv_label_set_text(recent_label, "or pick from recents:");
  lv_obj_set_style_text_color(recent_label, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_text_font(recent_label, &lv_font_montserrat_16, LV_PART_MAIN);

  lv_obj_set_grid_cell(
    recent_label,
    LV_GRID_ALIGN_START, 0, 1,
    LV_GRID_ALIGN_CENTER, 3, 1
  );

  // Recent colour swatches
  lv_obj_t *recent_row = lv_obj_create(screen);
  lv_obj_remove_style_all(recent_row);
  lv_obj_set_size(recent_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_layout(recent_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(recent_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    recent_row,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );
  lv_obj_set_style_pad_column(recent_row, 10, LV_PART_MAIN);

  static uint32_t recent_colours[RECENT_NUM] = {
    0xE52F32,
    0x347FDC,
    0x2EB15A,
    0xF4C51A,
    0x974EDB
  };

  for (int i = 0; i < RECENT_NUM; i++) {
    lv_obj_t *swatch = lv_button_create(recent_row);
    lv_obj_set_size(swatch, 36, 36);
    lv_obj_set_style_bg_color(
      swatch,
      lv_color_hex(recent_colours[i]),
      LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(swatch, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(swatch, 0, LV_PART_MAIN);
    // lv_obj_set_style_radius(swatch, 0, 0);
    lv_obj_set_style_pad_all(swatch, 0, LV_PART_MAIN);

    lv_obj_set_style_border_color(swatch, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_border_width(swatch, 0, LV_PART_MAIN);

    selection->choices[selection->count++] = swatch;

    lv_obj_add_event_cb(
      swatch,
      select_colour,
      LV_EVENT_CLICKED,
      selection
    );
  }

  lv_obj_set_grid_cell(
    recent_row,
    LV_GRID_ALIGN_STRETCH, 0, 1,
    LV_GRID_ALIGN_CENTER, 4, 1
  );

  // Confirm button
  lv_obj_t *confirm = lv_button_create(screen);
  lv_obj_set_size(confirm, 120, 28);
  set_bg_color_to_white(confirm);
  lv_obj_set_style_border_width(confirm, 0, LV_PART_MAIN);
  // lv_obj_set_style_radius(confirm, 0, 0);

  lv_obj_t *confirm_label = lv_label_create(confirm);
  lv_label_set_text(confirm_label, "Confirm");
  lv_obj_set_style_text_font(confirm_label, &lv_font_montserrat_16, LV_PART_MAIN);
  lv_obj_center(confirm_label);

  lv_obj_add_event_cb(
    confirm,
    confirm_colour_event,
    LV_EVENT_CLICKED,
    selection
  );

  lv_obj_set_grid_cell(
    confirm,
    LV_GRID_ALIGN_CENTER, 0, 1,
    LV_GRID_ALIGN_CENTER, 5, 1
  );

  return screen;
}