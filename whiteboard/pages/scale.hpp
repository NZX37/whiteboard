#pragma once

#include <lvgl.h>
#include <cstdlib>
#include <cmath>

#include "../geometry/geometry.hpp"
#include "../ui/nav_buttons.hpp"
#include "../ui/numpad.hpp"

inline constexpr int32_t touchsize = 50;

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
    constexpr int hitbox = touchsize / 2;

    lv_line_set_points(
      data->measurement_line,
      data->measurement_points,
      2
    );

    for (uint8_t i = 0; i < 2; i++) {
      lv_obj_set_pos(
        data->handles[i],
        static_cast<int32_t>(data->measurement_points[i].x) - hitbox,
        static_cast<int32_t>(data->measurement_points[i].y) - hitbox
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
    show_page(page::drawing);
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

    lv_obj_set_style_line_color(line, colour, LV_PART_MAIN);
    lv_obj_set_style_line_width(line, width, LV_PART_MAIN);
    lv_obj_set_style_line_rounded(line, true, LV_PART_MAIN);

    return line;
  }

}

/**
 * @brief Creates the known-length scale calibration page.
 *
 * The page uses Flex layouts:
 * - Header: back button and title.
 * - Main area: drawing canvas and control panel.
 * - Control panel: length input, numeric keypad and Done button.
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

  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(screen, 0, LV_PART_MAIN);

  lv_obj_set_layout(screen, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    screen,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  auto *data = new page_data{};

  lv_obj_add_event_cb(
    screen,
    delete_page_data_event,
    LV_EVENT_DELETE,
    data
  );

  // Header.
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

  make_back_btn(
    header,
    72,
    24,
    &undo,
    page::scale
  );

  lv_obj_t *title = lv_label_create(header);

  lv_label_set_text(title, "Place line on a known length");
  lv_obj_set_style_text_color(title, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_set_flex_grow(title, 1);

  // Main content.
  lv_obj_t *content = lv_obj_create(screen);

  lv_obj_set_size(content, LV_PCT(100), 0);
  lv_obj_set_flex_grow(content, 1);

  lv_obj_set_style_pad_all(content, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(content, 2, LV_PART_MAIN);
  lv_obj_set_style_border_width(content, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(content, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(content, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    content,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER
  );

  // Drawing canvas.
  data->canvas = lv_obj_create(content);

  lv_obj_set_size(data->canvas, 0, LV_PCT(100));
  lv_obj_set_flex_grow(data->canvas, 1);

  lv_obj_set_style_bg_color(
    data->canvas,
    lv_color_black(),
    LV_PART_MAIN
  );
  lv_obj_set_style_bg_opa(data->canvas, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_color(
    data->canvas,
    lv_color_white(),
    LV_PART_MAIN
  );
  lv_obj_set_style_border_width(data->canvas, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(data->canvas, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(data->canvas, 0, LV_PART_MAIN);

  lv_obj_clear_flag(data->canvas, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scrollbar_mode(
    data->canvas,
    LV_SCROLLBAR_MODE_OFF
  );

  // Right-hand control panel.
  lv_obj_t *controls = lv_obj_create(content);

  lv_obj_set_size(controls, 116, LV_PCT(100));

  lv_obj_set_style_pad_all(controls, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(controls, 2, LV_PART_MAIN);
  lv_obj_set_style_border_width(controls, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(controls, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(controls, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(controls, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    controls,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Length input row.
  lv_obj_t *input_row = lv_obj_create(controls);

  lv_obj_set_size(input_row, LV_PCT(100), 27);

  lv_obj_set_style_pad_all(input_row, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(input_row, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(input_row, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(input_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(input_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    input_row,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  data->textarea = lv_textarea_create(input_row);

  lv_obj_set_size(data->textarea, 78, 27);

  lv_textarea_set_one_line(data->textarea, true);
  lv_textarea_set_text(data->textarea, "120");

  lv_obj_set_style_bg_color(
    data->textarea,
    lv_color_black(),
    LV_PART_MAIN
  );
  lv_obj_set_style_bg_opa(
    data->textarea,
    LV_OPA_COVER,
    LV_PART_MAIN
  );
  lv_obj_set_style_text_color(
    data->textarea,
    lv_color_white(),
    LV_PART_MAIN
  );
  lv_obj_set_style_border_color(
    data->textarea,
    lv_color_white(),
    LV_PART_MAIN
  );
  lv_obj_set_style_border_width(
    data->textarea,
    1,
    LV_PART_MAIN
  );

  numpad_style_textarea(data->textarea);

  lv_obj_t *unit = lv_label_create(input_row);

  lv_label_set_text(unit, "cm");
  lv_obj_set_style_text_color(
    unit,
    lv_color_white(),
    LV_PART_MAIN
  );
  lv_obj_set_style_text_font(
    unit,
    &lv_font_montserrat_14,
    LV_PART_MAIN
  );
  lv_obj_set_style_text_align(
    unit,
    LV_TEXT_ALIGN_CENTER,
    LV_PART_MAIN
  );

  lv_obj_set_flex_grow(unit, 1);

  // Numeric keypad.
  data->numpad = make_numpad(
    controls,
    data->textarea,
    112,
    134
  );

  // Done button.
  lv_obj_t *done = lv_button_create(controls);

  lv_obj_set_size(done, 112, 32);

  set_bg_color_to_white(done);
  lv_obj_set_style_border_width(
    done,
    0,
    LV_PART_MAIN
  );

  lv_obj_t *done_label = lv_label_create(done);

  lv_label_set_text(done_label, "Done");
  lv_obj_set_style_text_color(
    done_label,
    lv_color_black(),
    LV_PART_MAIN
  );

  lv_obj_center(done_label);

  lv_obj_add_event_cb(
    done,
    save_calibration_event,
    LV_EVENT_CLICKED,
    data
  );

  // Resolve the final flex sizes before positioning canvas content.
  lv_obj_update_layout(screen);

  render_drawing(data->canvas, state.pending_drawing);

  // Initial measurement line.
  const int32_t canvas_width =
    lv_obj_get_width(data->canvas);

  const int32_t canvas_height =
    lv_obj_get_height(data->canvas);

  data->measurement_points[0] = {
    canvas_width * 0.19f,
    canvas_height * 0.78f
  };

  data->measurement_points[1] = {
    canvas_width * 0.75f,
    canvas_height * 0.78f
  };

  data->measurement_line = make_page_line(
    data->canvas,
    data->measurement_points,
    lv_color_hex(0x2878E8),
    3
  );

  // Draggable endpoints.
  for (uint8_t i = 0; i < 2; i++) {
    constexpr int visualsize = 10;

    data->handles[i] = lv_button_create(data->canvas);

    lv_obj_set_size(
      data->handles[i],
      touchsize,
      touchsize
    );

    lv_obj_set_style_bg_opa(
      data->handles[i],
      LV_OPA_TRANSP,
      LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
      data->handles[i],
      0,
      LV_PART_MAIN
    );

    lv_obj_set_style_shadow_width(
      data->handles[i],
      0,
      LV_PART_MAIN
    );

    lv_obj_set_style_pad_all(
      data->handles[i],
      0,
      LV_PART_MAIN
    );

    lv_obj_t *indicator = lv_obj_create(data->handles[i]);

    lv_obj_set_size(
      indicator,
      visualsize,
      visualsize
    );

    lv_obj_center(indicator);

    lv_obj_set_style_radius(indicator, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_color(
      indicator,
      lv_color_hex(0x2878E8),
      LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(
      indicator,
      LV_OPA_COVER,
      LV_PART_MAIN
    );
    lv_obj_set_style_border_width(
      indicator,
      0,
      LV_PART_MAIN
    );
    lv_obj_set_style_pad_all(
      indicator,
      0,
      LV_PART_MAIN
    );

    lv_obj_clear_flag(
      indicator,
      LV_OBJ_FLAG_CLICKABLE
    );

    lv_obj_add_event_cb(
      data->handles[i],
      handle_drag_event,
      LV_EVENT_PRESSING,
      data
    );
  }

  update_measurement(data);

  return screen;
}