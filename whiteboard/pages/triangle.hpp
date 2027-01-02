
#pragma once

#include <lvgl.h>
#include <math.h>
#include <stdlib.h>
#include "../ui/numpad.hpp"
#include "../geometry/geometry.hpp"

/**
 * @brief Stores the UI elements and state required by the triangle page.
 *
 * @code
 * triangle_page_data *data = nullptr;
 * @endcode
 */
struct triangle_page_data {
  lv_obj_t *angle1;    /**< Textarea for the first angle in degrees. */
  lv_obj_t *angle2;    /**< Textarea for the second angle in degrees. */
  lv_obj_t *triangle;  /**< LVGL line object used to draw the triangle. */
  numpad_data *numpad;  /**< Numeric keyboard used to edit the angle textareas. */
  lv_point_precise_t points[4]; /**< Three vertices plus the closing point. */
};

/**
 * @brief Recalculates the triangle from its two interior angles.
 *
 * @param data Triangle page state.
 * @return Nothing.
 *
 * @code
 * triangle_update(data);
 * @endcode
 */
inline void triangle_update(triangle_page_data *data) {
  float a = strtof(lv_textarea_get_text(data->angle1), nullptr);
  float b = strtof(lv_textarea_get_text(data->angle2), nullptr);

  if (a <= 0 || b <= 0 || a + b >= 180) return;

  constexpr float pi = 3.14159265358979323846f;

  float ar = a * pi / 180.0f;
  float br = b * pi / 180.0f;

  float base = 110.0f;
  float height = base / (1.0f / tanf(ar) + 1.0f / tanf(br));
  float apex_x = height / tanf(ar);

  if (height > 70.0f) {
    float scale = 70.0f / height;
    height *= scale;
    apex_x *= scale;
    base *= scale;
  }

  data->points[0] = {0, (int32_t)lroundf(height)};
  data->points[1] = {(int32_t)lroundf(apex_x), 0};
  data->points[2] = {(int32_t)lroundf(base), (int32_t)lroundf(height)};
  data->points[3] = data->points[0];

  lv_line_set_points(data->triangle, data->points, 4);
}

/**
 * @brief Updates the triangle when an angle field changes.
 *
 * @param e LVGL event.
 * @return Nothing.
 *
 * @code
 * lv_obj_add_event_cb(
 *   angle1,
 *   triangle_angle_event,
 *   LV_EVENT_VALUE_CHANGED,
 *   data
 * );
 * @endcode
 */
inline void triangle_angle_event(lv_event_t *e) {
  auto *data = static_cast<triangle_page_data *>(
    lv_event_get_user_data(e)
  );

  triangle_update(data);
}

/**
 * @brief Generates the configured triangle and opens the scale page.
 *
 * @param e LVGL click event containing the triangle page data.
 *
 * @code
 * lv_obj_add_event_cb(
 *   confirm,
 *   triangle_confirm_event,
 *   LV_EVENT_CLICKED,
 *   data
 * );
 * @endcode
 */
inline void triangle_confirm_event(lv_event_t *e) {
  auto *data = static_cast<triangle_page_data *>(
    lv_event_get_user_data(e)
  );

  if (data == nullptr) return;

  const float angle1 = strtof(
    lv_textarea_get_text(data->angle1),
    nullptr
  );

  const float angle2 = strtof(
    lv_textarea_get_text(data->angle2),
    nullptr
  );

  if (!std::isfinite(angle1) || !std::isfinite(angle2)) return;
  if (angle1 <= 0.0f || angle2 <= 0.0f) return;
  if (angle1 + angle2 >= 180.0f) return;

  constexpr float pi = 3.14159265358979323846f;
  constexpr float base = 110.0f;

  const float ar = angle1 * pi / 180.0f;
  const float br = angle2 * pi / 180.0f;

  const float tan_a = tanf(ar);
  const float tan_b = tanf(br);

  if (std::abs(tan_a) < 0.0001f) return;
  if (std::abs(tan_b) < 0.0001f) return;

  const float height = base / (
    1.0f / tan_a + 1.0f / tan_b
  );

  const float apex_x = height / tan_a;

  if (!std::isfinite(height) || !std::isfinite(apex_x)) return;
  if (height <= 0.0f) return;

  state.pending_drawing = {
    geometry::stroke{
      {0.0f, height},
      {apex_x, 0.0f},
      {base, height},
      {0.0f, height}
    }
  };

  show_page(page::scale);
}

/**
 * @brief Focuses the selected angle input and assigns it to the keyboard.
 *
 * @param e LVGL click event.
 * @return Nothing.
 *
 * @code
 * lv_obj_add_event_cb(
 *   angle1,
 *   triangle_select_input,
 *   LV_EVENT_CLICKED,
 *   keyboard
 * );
 * @endcode
 */
inline void triangle_select_input(lv_event_t *e) {
  lv_obj_t *keyboard = static_cast<lv_obj_t *>(
    lv_event_get_user_data(e)
  );

  lv_obj_t *textarea = static_cast<lv_obj_t*>(lv_event_get_target(e));

  lv_keyboard_set_textarea(keyboard, textarea);
  lv_obj_add_state(textarea, LV_STATE_FOCUSED);
}

/**
 * @brief Frees triangle page state when the screen is deleted.
 *
 * @param e LVGL delete event.
 * @return Nothing.
 *
 * @code
 * lv_obj_add_event_cb(
 *   screen,
 *   triangle_delete,
 *   LV_EVENT_DELETE,
 *   data
 * );
 * @endcode
 */
inline void triangle_delete(lv_event_t *e) {
  auto *data = static_cast<triangle_page_data *>(
    lv_event_get_user_data(e)
  );

  if (data != nullptr) {
    lv_free(data);
  }
}

/**
 * @brief Creates the triangle configuration page.
 *
 * @return The created screen.
 *
 * @code
 * lv_obj_t *screen = create_triangle();
 * lv_screen_load(screen);
 * @endcode
 */
inline lv_obj_t *create_triangle() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  set_bg_color_to_black(screen);

  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(screen, 4, LV_PART_MAIN);
  lv_obj_set_style_pad_row(screen, 4, LV_PART_MAIN);

  lv_obj_set_layout(screen, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    screen,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  auto *data = static_cast<triangle_page_data *>(
    lv_malloc(sizeof(triangle_page_data))
  );

  if (data == nullptr) return screen;

  // Header
  lv_obj_t *header = lv_obj_create(screen);

  lv_obj_set_size(header, LV_PCT(100), 32);
  lv_obj_set_style_pad_all(header, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(header, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(header, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(header, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    header,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *back = make_back_btn(
    header,
    32,
    32,
    &undo,
    page::shapes
  );

  lv_obj_t *title = lv_label_create(header);
  lv_label_set_text(title, "Triangle");
  lv_obj_set_style_text_color(title, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_flex_grow(title, 1);
  lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

  // Triangle container
  lv_obj_t *drawing_area = lv_obj_create(screen);

  lv_obj_set_size(drawing_area, LV_PCT(100), 80);
  lv_obj_set_style_pad_all(drawing_area, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(drawing_area, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(drawing_area, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(drawing_area, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(drawing_area, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    drawing_area,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Triangle drawing
  data->triangle = lv_line_create(drawing_area);

  lv_obj_set_size(data->triangle, 110, 70);

  lv_obj_set_style_line_color(
    data->triangle,
    lv_color_white(),
    LV_PART_MAIN
  );

  lv_obj_set_style_line_width(data->triangle, 7, LV_PART_MAIN);
  lv_obj_set_style_line_rounded(data->triangle, true, LV_PART_MAIN);

  // Bottom container
  lv_obj_t *bottom = lv_obj_create(screen);

  lv_obj_set_size(bottom, LV_PCT(100), 112);
  lv_obj_set_style_pad_all(bottom, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_column(bottom, 4, LV_PART_MAIN);
  lv_obj_set_style_border_width(bottom, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(bottom, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(bottom, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(bottom, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    bottom,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER
  );

  // Input container
  lv_obj_t *input_area = lv_obj_create(bottom);

  lv_obj_set_size(input_area, 168, LV_PCT(100));
  lv_obj_set_style_pad_all(input_area, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_row(input_area, 4, LV_PART_MAIN);
  lv_obj_set_style_border_width(input_area, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(input_area, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(input_area, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(input_area, LV_FLEX_FLOW_COLUMN);

  // Angle 1 row
  lv_obj_t *row1 = lv_obj_create(input_area);

  lv_obj_set_size(row1, LV_PCT(100), 32);
  lv_obj_set_style_pad_all(row1, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(row1, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(row1, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(row1, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(row1, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    row1,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *label1 = lv_label_create(row1);
  lv_label_set_text(label1, "Angle 1:");
  lv_obj_set_style_text_color(label1, lv_color_white(), LV_PART_MAIN);

  data->angle1 = lv_textarea_create(row1);
  lv_obj_set_size(data->angle1, 80, 30);
  lv_textarea_set_one_line(data->angle1, true);
  lv_textarea_set_text(data->angle1, "30");

  lv_obj_t *degree1 = lv_label_create(row1);
  lv_label_set_text(degree1, "°");
  lv_obj_set_style_text_color(degree1, lv_color_white(), LV_PART_MAIN);

  // Angle 2 row
  lv_obj_t *row2 = lv_obj_create(input_area);

  lv_obj_set_size(row2, LV_PCT(100), 32);
  lv_obj_set_style_pad_all(row2, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(row2, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(row2, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(row2, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(row2, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    row2,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *label2 = lv_label_create(row2);
  lv_label_set_text(label2, "Angle 2:");
  lv_obj_set_style_text_color(label2, lv_color_white(), LV_PART_MAIN);

  data->angle2 = lv_textarea_create(row2);
  lv_obj_set_size(data->angle2, 80, 30);
  lv_textarea_set_one_line(data->angle2, true);
  lv_textarea_set_text(data->angle2, "90");

  lv_obj_t *degree2 = lv_label_create(row2);
  lv_label_set_text(degree2, "°");
  lv_obj_set_style_text_color(degree2, lv_color_white(), LV_PART_MAIN);

  // Style angle inputs
  lv_obj_t *inputs[] = {
    data->angle1,
    data->angle2
  };

  for (lv_obj_t *input : inputs) {
    lv_obj_set_style_bg_color(input, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(input, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_text_color(input, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_border_color(input, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_border_width(input, 1, LV_PART_MAIN);
    // lv_obj_set_style_radius(input, 0, 0);
    lv_obj_set_style_pad_all(input, 3, LV_PART_MAIN);
  }

  // Confirm button
  lv_obj_t *confirm = lv_button_create(input_area);
  lv_obj_set_size(confirm, LV_PCT(100), 28);

  
  lv_obj_add_event_cb(
    confirm,
    triangle_confirm_event,
    LV_EVENT_CLICKED,
    data
  );

  lv_obj_t *confirm_label = lv_label_create(confirm);
  lv_label_set_text(confirm_label, "Confirm");
  lv_obj_center(confirm_label);
  
  set_bg_color_to_white(confirm);

  // Numeric keypad.
  data->numpad = make_numpad(
    bottom,
    data->angle1,
    100,
    110
  );

  numpad_attach_textarea(data->numpad, data->angle2);

  // Update triangle when values change
  lv_obj_add_event_cb(
    data->angle1,
    triangle_angle_event,
    LV_EVENT_VALUE_CHANGED,
    data
  );

  lv_obj_add_event_cb(
    data->angle2,
    triangle_angle_event,
    LV_EVENT_VALUE_CHANGED,
    data
  );

  // Free page state on deletion
  lv_obj_add_event_cb(
    screen,
    triangle_delete,
    LV_EVENT_DELETE,
    data
  );

  triangle_update(data);

  return screen;
}
