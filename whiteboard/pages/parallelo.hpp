#pragma once

#include <lvgl.h>

#include <cmath>
#include <cstdlib>
#include "../ui/numpad.hpp"
#include "../geometry/geometry.hpp"

// #include "navigation.hpp"

/**
 * @brief Stores the widgets and drawing data for the parallelogram page.
 *
 * @param angle Input for the interior angle in degrees.
 * @param ratio Input for the width-to-height ratio.
 * @param preview Container in which the parallelogram is drawn.
 * @param shape Line object representing the parallelogram.
 * @param angle_arc Line object representing the angle marker.
 * @param keyboard Built-in numeric keyboard.
 * @param points Vertices of the parallelogram.
 * @param arc_points Vertices of the angle marker.
 *
 * @code
 * lv_obj_t *screen = create_parallelogram();
 * lv_screen_load(screen);
 * @endcode
 */
struct parallelogram_page_data {
  lv_obj_t *angle;
  lv_obj_t *ratio;
  lv_obj_t *preview;
  lv_obj_t *shape;
  lv_obj_t *angle_arc;
  numpad_data *numpad;

  lv_point_precise_t points[5];
  lv_point_precise_t arc_points[10];
};

/**
 * @brief Redraws the parallelogram using the current input values.
 *
 * The width-to-height ratio determines the base width, while the angle
 * determines the horizontal offset of the slanted sides.
 *
 * @param data Page data containing the inputs and drawing objects.
 *
 * @code
 * parallelogram_update(data);
 * @endcode
 */
inline void parallelogram_update(parallelogram_page_data *data) {
  if (!data) return;

  const float angle = strtof(lv_textarea_get_text(data->angle), nullptr);
  const float ratio = strtof(lv_textarea_get_text(data->ratio), nullptr);

  if (!std::isfinite(angle) || !std::isfinite(ratio)) return;
  if (angle <= 0.0f || angle >= 180.0f || ratio <= 0.0f) return;

  constexpr float pi = 3.141592653589793238462643383279502884f;
  constexpr float degrees_to_radians = pi / 180.0f;

  const float radians = angle * degrees_to_radians;
  const float tangent = std::tan(radians);

  if (std::abs(tangent) < 0.0001f) return;

  const float available_width = static_cast<float>(
    lv_obj_get_content_width(data->preview)
  );

  const float available_height = static_cast<float>(
    lv_obj_get_content_height(data->preview)
  );

  if (available_width <= 0.0f || available_height <= 0.0f) return;

  // Start with a convenient height, then scale the complete shape to fit.
  float height = available_height * 0.75f;
  float width = ratio * height;
  float offset = height / tangent;

  const float total_width = width + std::abs(offset);

  const float scale = std::min(
    1.0f,
    std::min(
      available_width * 0.85f / total_width,
      available_height * 0.85f / height
    )
  );

  height *= scale;
  width *= scale;
  offset *= scale;

  const float min_x = std::min(0.0f, offset);
  const float shape_width = width + std::abs(offset);

  const float left = (
    available_width - shape_width
  ) / 2.0f;

  const float top = (
    available_height - height
  ) / 2.0f;

  const float bottom_left_x = left - min_x;
  const float top_left_x = bottom_left_x + offset;

  data->points[0] = {
    top_left_x,
    top
  };

  data->points[1] = {
    top_left_x + width,
    top
  };

  data->points[2] = {
    bottom_left_x + width,
    top + height
  };

  data->points[3] = {
    bottom_left_x,
    top + height
  };

  data->points[4] = data->points[0];

  lv_line_set_points(data->shape, data->points, 5);

  // Draw the angle arc from the base towards the slanted side.
  constexpr float arc_radius = 22.0f;

  for (int i = 0; i <= 9; i++) {
    const float fraction = static_cast<float>(i) / 9.0f;
    const float arc_angle = -radians * fraction;

    data->arc_points[i] = {
      bottom_left_x + arc_radius * std::cos(arc_angle),
      top + height + arc_radius * std::sin(arc_angle)
    };
  }

  lv_line_set_points(data->angle_arc, data->arc_points, 10);
}

/**
 * @brief Switches the numeric keyboard to the selected textarea.
 *
 * @param e LVGL event.
 *
 * @code
 * lv_obj_add_event_cb(
 *   textarea,
 *   parallelogram_select_input,
 *   LV_EVENT_CLICKED,
 *   keyboard
 * );
 * @endcode
 */
inline void parallelogram_select_input(lv_event_t *e) {
  auto *keyboard = static_cast<lv_obj_t *>(
    lv_event_get_user_data(e)
  );

  auto *textarea = static_cast<lv_obj_t *>(
    lv_event_get_target(e)
  );

  lv_keyboard_set_textarea(keyboard, textarea);
  lv_obj_add_state(textarea, LV_STATE_FOCUSED);
}

/**
 * @brief Updates the parallelogram when an input changes.
 *
 * @param e LVGL event containing the page data.
 *
 * @code
 * lv_obj_add_event_cb(
 *   textarea,
 *   parallelogram_input_event,
 *   LV_EVENT_VALUE_CHANGED,
 *   data
 * );
 * @endcode
 */
inline void parallelogram_input_event(lv_event_t *e) {
  auto *data = static_cast<parallelogram_page_data *>(
    lv_event_get_user_data(e)
  );

  parallelogram_update(data);
}

/**
 * @brief Generates the configured parallelogram and opens the scale page.
 *
 * @param e LVGL click event containing the parallelogram page data.
 *
 * @code
 * lv_obj_add_event_cb(
 *   confirm,
 *   parallelogram_confirm_event,
 *   LV_EVENT_CLICKED,
 *   data
 * );
 * @endcode
 */
inline void parallelogram_confirm_event(lv_event_t *e) {
  auto *data = static_cast<parallelogram_page_data *>(
    lv_event_get_user_data(e)
  );

  if (data == nullptr) return;

  const float angle = strtof(
    lv_textarea_get_text(data->angle),
    nullptr
  );

  const float ratio = strtof(
    lv_textarea_get_text(data->ratio),
    nullptr
  );

  if (!std::isfinite(angle) || !std::isfinite(ratio)) return;
  if (angle <= 0.0f || angle >= 180.0f || ratio <= 0.0f) return;

  constexpr float pi = 3.14159265358979323846f;
  constexpr float height = 100.0f;

  const float radians = angle * pi / 180.0f;
  const float tangent = std::tan(radians);

  if (std::abs(tangent) < 0.0001f) return;

  const float width = ratio * height;
  const float offset = height / tangent;
  const float min_x = std::min(0.0f, offset);

  const float bottom_left_x = -min_x;
  const float top_left_x = bottom_left_x + offset;

  state.pending_drawing = {
    geometry::stroke{
      {top_left_x, 0.0f},
      {top_left_x + width, 0.0f},
      {bottom_left_x + width, height},
      {bottom_left_x, height},
      {top_left_x, 0.0f}
    }
  };

  show_page(page::scale);
}

/**
 * @brief Frees the page data when the screen is deleted.
 *
 * @param e LVGL delete event.
 *
 * @code
 * lv_obj_add_event_cb(
 *   screen,
 *   parallelogram_delete,
 *   LV_EVENT_DELETE,
 *   data
 * );
 * @endcode
 */
inline void parallelogram_delete(lv_event_t *e) {
  auto *data = static_cast<parallelogram_page_data *>(
    lv_event_get_user_data(e)
  );

  lv_free(data);
}

/**
 * @brief Creates the parallelogram configuration page.
 *
 * @return The newly created LVGL screen.
 *
 * @code
 * lv_obj_t *screen = create_parallelogram();
 * lv_screen_load(screen);
 * @endcode
 */
inline lv_obj_t *create_parallelo() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  set_bg_color_to_black(screen);

  lv_obj_set_style_pad_all(screen, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(screen, 2, LV_PART_MAIN);

  lv_obj_set_layout(screen, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    screen,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  auto *data = static_cast<parallelogram_page_data *>(
    lv_malloc(sizeof(parallelogram_page_data))
  );

  if (!data) {
    lv_obj_delete(screen);
    return nullptr;
  }

  // Header.
  lv_obj_t *header = lv_obj_create(screen);

  lv_obj_set_width(header, LV_PCT(100));
  lv_obj_set_height(header, 30);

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

  make_back_btn(header, 32, 32, &undo, page::shapes);

  lv_obj_t *title = lv_label_create(header);
  lv_label_set_text(title, "Parallelogram");
  lv_obj_set_style_text_color(title, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);

  // Main content.
  lv_obj_t *content = lv_obj_create(screen);

  lv_obj_set_width(content, LV_PCT(100));
  lv_obj_set_flex_grow(content, 1);

  lv_obj_set_style_pad_all(content, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(content, 2, LV_PART_MAIN);
  lv_obj_set_style_border_width(content, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(content, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(content, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    content,
    LV_FLEX_ALIGN_SPACE_BETWEEN,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Left side: preview and inputs.
  lv_obj_t *left_panel = lv_obj_create(content);

  lv_obj_set_width(left_panel, 210);
  lv_obj_set_height(left_panel, LV_PCT(100));

  lv_obj_set_style_pad_all(left_panel, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(left_panel, 2, LV_PART_MAIN);
  lv_obj_set_style_border_width(left_panel, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(left_panel, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(left_panel, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(left_panel, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    left_panel,
    LV_FLEX_ALIGN_SPACE_BETWEEN,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Parallelogram preview.
  data->preview = lv_obj_create(left_panel);

  lv_obj_set_width(data->preview, LV_PCT(100));
  lv_obj_set_flex_grow(data->preview, 1);

  lv_obj_set_style_pad_all(data->preview, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(data->preview, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(data->preview, LV_OPA_TRANSP, LV_PART_MAIN);

  data->shape = lv_line_create(data->preview);

  lv_obj_set_style_line_color(
    data->shape,
    lv_color_white(),
    LV_PART_MAIN
  );

  lv_obj_set_style_line_width(data->shape, 5, LV_PART_MAIN);

  data->angle_arc = lv_line_create(data->preview);

  lv_obj_set_style_line_color(
    data->angle_arc,
    lv_color_white(),
    LV_PART_MAIN
  );

  lv_obj_set_style_line_width(data->angle_arc, 4, LV_PART_MAIN);

  // Input rows.
  lv_obj_t *inputs = lv_obj_create(left_panel);

  lv_obj_set_width(inputs, LV_PCT(100));
  lv_obj_set_height(inputs, 64);

  lv_obj_set_style_pad_all(inputs, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(inputs, 2, LV_PART_MAIN);
  lv_obj_set_style_border_width(inputs, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(inputs, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(inputs, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(inputs, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    inputs,
    LV_FLEX_ALIGN_SPACE_BETWEEN,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Create the two textareas.
  lv_obj_t *angle_row = lv_obj_create(inputs);

  lv_obj_set_width(angle_row, LV_PCT(100));
  lv_obj_set_height(angle_row, 30);

  lv_obj_set_style_pad_all(angle_row, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(angle_row, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(angle_row, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(angle_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(angle_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    angle_row,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *angle_label = lv_label_create(angle_row);
  lv_label_set_text(angle_label, "Angle:");
  lv_obj_set_width(angle_label, 65);
  lv_obj_set_style_text_color(angle_label, lv_color_white(), LV_PART_MAIN);

  data->angle = lv_textarea_create(angle_row);

  lv_obj_set_flex_grow(data->angle, 1);
  lv_textarea_set_one_line(data->angle, true);
  lv_textarea_set_text(data->angle, "45");

  lv_obj_set_style_bg_color(
    data->angle,
    lv_color_black(),
    LV_PART_MAIN
  );

  lv_obj_set_style_text_color(
    data->angle,
    lv_color_white(),
    LV_PART_MAIN
  );

  lv_obj_set_style_border_color(
    data->angle,
    lv_color_white(),
    LV_PART_MAIN
  );

  lv_obj_set_style_border_width(data->angle, 1, LV_PART_MAIN);

  lv_obj_set_style_bg_opa(
    data->angle,
    LV_OPA_TRANSP,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_side(
    data->angle,
    LV_BORDER_SIDE_LEFT,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_width(
    data->angle,
    2,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_color(
    data->angle,
    lv_color_white(),
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_anim_time(
    data->angle,
    500,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_t *degree_label = lv_label_create(angle_row);
  lv_label_set_text(degree_label, "°");
  lv_obj_set_style_text_color(
    degree_label,
    lv_color_white(),
    0
  );

  lv_obj_t *ratio_row = lv_obj_create(inputs);

  lv_obj_set_width(ratio_row, LV_PCT(100));
  lv_obj_set_height(ratio_row, 30);

  lv_obj_set_style_pad_all(ratio_row, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(ratio_row, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(ratio_row, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(ratio_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(ratio_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    ratio_row,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *ratio_label = lv_label_create(ratio_row);
  lv_label_set_text(ratio_label, "Width/\nHeight:");
  lv_obj_set_width(ratio_label, 65);
  lv_obj_set_style_text_color(
    ratio_label,
    lv_color_white(),
    LV_PART_MAIN
  );

  data->ratio = lv_textarea_create(ratio_row);

  lv_obj_set_flex_grow(data->ratio, 1);
  lv_textarea_set_one_line(data->ratio, true);
  lv_textarea_set_text(data->ratio, "2");

  lv_obj_set_style_bg_color(
    data->ratio,
    lv_color_black(),
    LV_PART_MAIN
  );

  lv_obj_set_style_text_color(
    data->ratio,
    lv_color_white(),
    LV_PART_MAIN
  );

  lv_obj_set_style_border_color(
    data->ratio,
    lv_color_white(),
    LV_PART_MAIN
  );

  lv_obj_set_style_border_width(data->ratio, 1, LV_PART_MAIN);

  lv_obj_set_style_bg_opa(
    data->ratio,
    LV_OPA_TRANSP,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_side(
    data->ratio,
    LV_BORDER_SIDE_LEFT,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_width(
    data->ratio,
    2,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_color(
    data->ratio,
    lv_color_white(),
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_anim_time(
    data->ratio,
    500,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  // Numeric keypad.
  data->numpad = make_numpad(
    content,
    data->angle,
    100,
    110
  );

  numpad_attach_textarea(data->numpad, data->ratio);

  lv_obj_add_event_cb(
    data->angle,
    parallelogram_input_event,
    LV_EVENT_VALUE_CHANGED,
    data
  );

  lv_obj_add_event_cb(
    data->ratio,
    parallelogram_input_event,
    LV_EVENT_VALUE_CHANGED,
    data
  );

  // Confirm button.
  lv_obj_t *confirm = lv_button_create(left_panel);

  lv_obj_set_width(confirm, LV_PCT(100));
  lv_obj_set_height(confirm, 36);

  set_bg_color_to_white(confirm);

  // lv_obj_set_style_radius(confirm, 0, 0);

  lv_obj_t *confirm_label = lv_label_create(confirm);

  lv_label_set_text(confirm_label, "Confirm");

  lv_obj_center(confirm_label);

  lv_obj_add_event_cb(
    confirm,
    parallelogram_confirm_event,
    LV_EVENT_CLICKED,
    data
  );

  // Initial preview and cleanup.
  lv_obj_add_event_cb(
    screen,
    parallelogram_delete,
    LV_EVENT_DELETE,
    data
  );

  parallelogram_update(data);

  return screen;
}
