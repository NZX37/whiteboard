#pragma once

#include <lvgl.h>
#include <cstdlib>
#include <algorithm>
#include <cmath>

#include "../geometry/geometry.hpp"
#include "../ui/nav_buttons.hpp"
#include "../ui/numpad.hpp"

/**
 * @brief Renders a drawing centred and scaled to fit the canvas.
 *
 * @param parent Canvas container.
 * @param drawing Drawing containing individual pen strokes.
 *
 * @code
 * render_drawing(data->canvas, state.pending_text);
 * @endcode
 */
inline void render_drawing(
  lv_obj_t *parent,
  const geometry::drawing &drawing
) {
  constexpr float margin = 12.0f;
  constexpr int32_t line_width = 2;

  if (drawing.empty()) return;

  const geometry::bounds bounds =
    geometry::calculate_bounds(drawing);

  if (!bounds.valid) return;

  const float canvas_width =
    static_cast<float>(lv_obj_get_width(parent));

  const float canvas_height =
    static_cast<float>(lv_obj_get_height(parent));

  const float drawing_width = bounds.width();
  const float drawing_height = bounds.height();

  const float available_width = canvas_width - 2.0f * margin;
  const float available_height = canvas_height - 2.0f * margin;

  if (available_width <= 0.0f || available_height <= 0.0f) {
    return;
  }

  float scale = 1.0f;

  if (drawing_width > 0.0f && drawing_height > 0.0f) {
    scale = std::min(
      available_width / drawing_width,
      available_height / drawing_height
    );
  }
  else if (drawing_width > 0.0f) {
    scale = available_width / drawing_width;
  }
  else if (drawing_height > 0.0f) {
    scale = available_height / drawing_height;
  }

  const float offset_x =
    (canvas_width - drawing_width * scale) / 2.0f;

  const float offset_y =
    (canvas_height - drawing_height * scale) / 2.0f;

  for (const auto &stroke : drawing) {
    if (stroke.size() < 2) continue;

    auto *points = new lv_point_precise_t[stroke.size()];

    for (size_t i = 0; i < stroke.size(); i++) {
      points[i].x =
        offset_x + (stroke[i].x - bounds.min_x) * scale;

      points[i].y =
        offset_y + (stroke[i].y - bounds.min_y) * scale;
    }

    lv_obj_t *line = lv_line_create(parent);

    Serial.printf(
      "Line object: %d x %d\n",
      static_cast<int>(lv_obj_get_width(line)),
      static_cast<int>(lv_obj_get_height(line))
    );

    lv_obj_set_pos(line, 0, 0);
    lv_obj_set_size(
      line,
      lv_obj_get_width(parent),
      lv_obj_get_height(parent)
    );

    // The line's coordinate space must cover the entire canvas.
    lv_obj_set_pos(line, 0, 0);
    lv_obj_set_size(
      line,
      static_cast<int32_t>(canvas_width),
      static_cast<int32_t>(canvas_height)
    );

    lv_obj_set_style_line_color(line, lv_color_white(), 0);
    lv_obj_set_style_line_width(line, line_width, 0);
    lv_obj_set_style_line_rounded(line, true, 0);

    Serial.printf(
      "Canvas: %.0f x %.0f | Stroke: %u | First point: %.1f, %.1f\n",
      canvas_width,
      canvas_height,
      static_cast<unsigned>(stroke.size()),
      points[0].x,
      points[0].y
    );

    lv_line_set_points(
      line,
      points,
      static_cast<uint32_t>(stroke.size())
    );

    lv_obj_add_event_cb(
      line,
      [](lv_event_t *event) {
        delete[] static_cast<lv_point_precise_t *>(
          lv_event_get_user_data(event)
        );
      },
      LV_EVENT_DELETE,
      points
    );
  }
}

/**
 * @brief Stores the result of a known-length calibration.
 *
 * reference contains one stroke with two endpoints.
 * known_length_mm is the physical distance between those endpoints.
 */
namespace scale_page {

  struct calibration_result {
    geometry::drawing reference;
    float known_length_mm = 0.0f;
    bool valid = false;
  };

  inline calibration_result result;

  /**
   * @brief Holds the interactive state of the calibration page.
   */
  struct page_data {
    lv_obj_t *canvas;
    lv_obj_t *measurement_line;
    lv_obj_t *handles[2];
    lv_obj_t *textarea;
    numpad_data *numpad;

    lv_point_precise_t measurement_points[2];

    lv_point_precise_t house_points[6][2];

    lv_obj_t *house_lines[6];

    uint8_t dragging_handle = 0;
  };

  /**
   * @brief Updates the measurement line and its endpoint handles.
   *
   * @param data Calibration page state.
   */
  inline void update_measurement(page_data *data) {
    lv_line_set_points(
      data->measurement_line,
      data->measurement_points,
      2
    );

    for (uint8_t i = 0; i < 2; i++) {
      lv_obj_set_pos(
        data->handles[i],
        static_cast<int32_t>(data->measurement_points[i].x) - 5,
        static_cast<int32_t>(data->measurement_points[i].y) - 5
      );
    }
  }

  /**
   * @brief Moves a measurement endpoint while dragging its handle.
   *
   * @param event LVGL pointer event.
   */
  inline void handle_drag_event(lv_event_t *event) {
    auto *data = static_cast<page_data *>(lv_event_get_user_data(event));

    if (!data) return;

    lv_point_t pointer;
    lv_indev_get_point(lv_event_get_indev(event), &pointer);

    lv_area_t canvas_area;
    lv_obj_get_coords(data->canvas, &canvas_area);

    const int32_t canvas_width =
      lv_obj_get_width(data->canvas);

    const int32_t canvas_height =
      lv_obj_get_height(data->canvas);

    const uint8_t index = static_cast<uint8_t>(
      reinterpret_cast<uintptr_t>(lv_event_get_target(event)) ==
      reinterpret_cast<uintptr_t>(data->handles[1])
    );

    int32_t x = pointer.x - canvas_area.x1;
    int32_t y = pointer.y - canvas_area.y1;

    x = LV_CLAMP(6, x, canvas_width - 6);
    y = LV_CLAMP(6, y, canvas_height - 6);

    data->measurement_points[index].x = x;
    data->measurement_points[index].y = y;

    update_measurement(data);
  }

  /**
   * @brief Saves the selected reference line and its physical length.
   *
   * @param event LVGL click event.
   */
  inline void save_calibration_event(lv_event_t *event) {
    auto *data = static_cast<page_data *>(lv_event_get_user_data(event));

    if (!data) return;

    const char *text = lv_textarea_get_text(data->textarea);
    char *end = nullptr;

    const float centimetres = std::strtof(text, &end);

    if (end == text || !std::isfinite(centimetres) || centimetres <= 0.0f) {
      return;
    }

    result.reference = {
      geometry::make_line(
        {
          static_cast<float>(data->measurement_points[0].x),
          static_cast<float>(data->measurement_points[0].y)
        },
        {
          static_cast<float>(data->measurement_points[1].x),
          static_cast<float>(data->measurement_points[1].y)
        }
      )
    };

    result.known_length_mm = centimetres * 10.0f;
    result.valid = true;
  }

  /**
   * @brief Releases the calibration page state.
   *
   * @param event LVGL delete event.
   */
  inline void delete_page_data_event(lv_event_t *event) {
    auto *data = static_cast<page_data *>(lv_event_get_user_data(event));
    delete data;
  }

  /**
   * @brief Creates a line object using points stored in page_data.
   *
   * @param parent Parent LVGL object.
   * @param points Two line endpoints.
   * @param colour Line colour.
   * @param width Line thickness.
   * @return Created line object.
   */
  inline lv_obj_t *make_page_line(
    lv_obj_t *parent,
    lv_point_precise_t *points,
    lv_color_t colour,
    int32_t width
  ) {
    lv_obj_t *line = lv_line_create(parent);

    lv_line_set_points(line, points, 2);

    lv_obj_set_style_line_color(line, colour, 0);
    lv_obj_set_style_line_width(line, width, 0);
    lv_obj_set_style_line_rounded(line, true, 0);

    return line;
  }

}

/**
 * @brief Creates the known-length scale calibration page.
 *
 * The user enters a physical length in centimetres and positions
 * the two endpoints of a reference line on the canvas.
 *
 * @return The newly created screen.
 *
 * @code
 * lv_obj_t *screen = create_scale();
 * lv_screen_load(screen);
 * @endcode
 */
inline lv_obj_t *create_scale() {
  using namespace scale_page;

  lv_obj_t *screen = lv_obj_create(nullptr);

  set_bg_color_to_black(screen);

  lv_obj_set_style_border_width(screen, 0, 0);
  lv_obj_set_style_pad_all(screen, 0, 0);

  auto *data = new page_data{};

  lv_obj_add_event_cb(
    screen,
    delete_page_data_event,
    LV_EVENT_DELETE,
    data
  );

  // Back button
  lv_obj_t *back = make_back_btn(
    screen,
    72,
    24,
    &undo,
    state.last_page
  );

  lv_obj_set_pos(back, 1, 1);

  // Title
  lv_obj_t *title = lv_label_create(screen);

  lv_label_set_text(title, "Place line on a known length");
  lv_obj_set_style_text_color(title, lv_color_white(), 0);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
  lv_obj_align(title, LV_ALIGN_TOP_MID, 35, 5);

  // Canvas
  data->canvas = lv_obj_create(screen);

  lv_obj_set_size(data->canvas, 200, 208);
  lv_obj_set_pos(data->canvas, 0, 32);

  lv_obj_set_style_bg_color(data->canvas, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(data->canvas, LV_OPA_COVER, 0);
  lv_obj_set_style_border_color(data->canvas, lv_color_white(), 0);
  lv_obj_set_style_border_width(data->canvas, 1, 0);
  lv_obj_set_style_radius(data->canvas, 0, 0);
  lv_obj_set_style_pad_all(data->canvas, 0, 0);

  Serial.printf("Rendered %u strokes\n", static_cast<unsigned>(state.pending_text.size()));

  render_drawing(data->canvas, state.pending_text);

  // House preview
  const lv_color_t white = lv_color_white();

  // data->house_points[0][0] = {38, 53};
  // data->house_points[0][1] = {94, 20};

  // data->house_points[1][0] = {94, 20};
  // data->house_points[1][1] = {150, 53};

  // data->house_points[2][0] = {38, 53};
  // data->house_points[2][1] = {150, 53};

  // data->house_points[3][0] = {39, 65};
  // data->house_points[3][1] = {149, 65};

  // data->house_points[4][0] = {39, 65};
  // data->house_points[4][1] = {39, 144};

  // data->house_points[5][0] = {39, 144};
  // data->house_points[5][1] = {149, 144};

  // for (uint8_t i = 0; i < 6; i++) {
  //   data->house_lines[i] = make_page_line(
  //     data->canvas,
  //     data->house_points[i],
  //     white,
  //     2
  //   );
  // }

  // // Right wall
  // static lv_point_precise_t right_wall[] = {
  //   {149, 65},
  //   {149, 144}
  // };

  // make_page_line(data->canvas, right_wall, white, 2);

  // // Door
  // static lv_point_precise_t door_left[] = {
  //   {85, 144},
  //   {85, 97}
  // };

  // static lv_point_precise_t door_top[] = {
  //   {85, 97},
  //   {105, 97}
  // };

  // static lv_point_precise_t door_right[] = {
  //   {105, 97},
  //   {105, 144}
  // };

  // make_page_line(data->canvas, door_left, white, 2);
  // make_page_line(data->canvas, door_top, white, 2);
  // make_page_line(data->canvas, door_right, white, 2);

  // // Window
  // static lv_point_precise_t window_top[] = {
  //   {51, 81},
  //   {74, 81}
  // };

  // static lv_point_precise_t window_right[] = {
  //   {74, 81},
  //   {74, 104}
  // };

  // static lv_point_precise_t window_bottom[] = {
  //   {74, 104},
  //   {51, 104}
  // };

  // static lv_point_precise_t window_left[] = {
  //   {51, 104},
  //   {51, 81}
  // };

  // make_page_line(data->canvas, window_top, white, 2);
  // make_page_line(data->canvas, window_right, white, 2);
  // make_page_line(data->canvas, window_bottom, white, 2);
  // make_page_line(data->canvas, window_left, white, 2);

  // Measurement line
  data->measurement_points[0] = {38, 162};
  data->measurement_points[1] = {150, 162};

  data->measurement_line = make_page_line(
    data->canvas,
    data->measurement_points,
    lv_color_hex(0x2878E8),
    3
  );

  // Draggable endpoints
  for (uint8_t i = 0; i < 2; i++) {
    data->handles[i] = lv_button_create(data->canvas);

    lv_obj_set_size(data->handles[i], 10, 10);
    lv_obj_set_style_radius(data->handles[i], 0, 0);
    lv_obj_set_style_bg_color(
      data->handles[i],
      lv_color_hex(0x2878E8),
      0
    );
    lv_obj_set_style_border_width(data->handles[i], 0, 0);

    lv_obj_add_event_cb(
      data->handles[i],
      handle_drag_event,
      LV_EVENT_PRESSING,
      data
    );
  }

  update_measurement(data);

  // Length input
  data->textarea = lv_textarea_create(screen);

  lv_obj_set_size(data->textarea, 78, 27);
  lv_obj_set_pos(data->textarea, 208, 32);

  lv_textarea_set_one_line(data->textarea, true);
  lv_textarea_set_text(data->textarea, "120");

  lv_obj_set_style_bg_color(data->textarea, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(data->textarea, LV_OPA_COVER, 0);
  lv_obj_set_style_text_color(data->textarea, white, 0);
  lv_obj_set_style_border_color(data->textarea, white, 0);
  lv_obj_set_style_border_width(data->textarea, 1, 0);
  lv_obj_set_style_radius(data->textarea, 0, 0);

  // Unit
  lv_obj_t *unit = lv_label_create(screen);

  lv_label_set_text(unit, "cm");
  lv_obj_set_style_text_color(unit, white, 0);
  lv_obj_set_style_text_font(unit, &lv_font_montserrat_14, 0);
  lv_obj_set_size(unit, 32, 27);
  lv_obj_set_style_border_color(unit, white, 0);
  lv_obj_set_style_border_width(unit, 1, 0);
  lv_obj_set_style_text_align(unit, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_align_to(unit, data->textarea, LV_ALIGN_OUT_RIGHT_MID, 0, 0);

  // Numeric keypad
  data->numpad = make_numpad(
    screen,
    data->textarea,
    112,
    134
  );

  lv_obj_set_pos(data->numpad->container, 208, 64);

  // Done button
  lv_obj_t *done = lv_button_create(screen);

  lv_obj_set_size(done, 112, 32);
  lv_obj_set_pos(done, 208, 208);

  lv_obj_set_style_bg_color(done, white, 0);
  lv_obj_set_style_bg_opa(done, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(done, 0, 0);
  lv_obj_set_style_border_width(done, 0, 0);

  lv_obj_t *done_label = lv_label_create(done);

  lv_label_set_text(done_label, "Done");
  lv_obj_set_style_text_color(done_label, lv_color_black(), 0);
  lv_obj_center(done_label);

  lv_obj_add_event_cb(
    done,
    save_calibration_event,
    LV_EVENT_CLICKED,
    data
  );

  return screen;
}
