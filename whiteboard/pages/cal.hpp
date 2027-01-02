#pragma once

#include <lvgl.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string_view>

#include "../ui/nav_buttons.hpp"
#include "../ui/numpad.hpp"
#include "../geometry/geometry.hpp"
#include "../geometry/text.hpp"

/**
 * @brief Stores the input fields and keyboard for the calendar page.
 */
struct cal_page_data {
  lv_obj_t *year;
  lv_obj_t *month;
  numpad_data *numpad;
};

/**
 * @brief Returns whether a year is a Gregorian leap year.
 *
 * @param year Calendar year.
 * @return True if February has 29 days.
 *
 * @code
 * bool leap = cal_is_leap_year(2028);
 * @endcode
 */
inline bool cal_is_leap_year(int year) {
  return year % 400 == 0 ||
    (year % 4 == 0 && year % 100 != 0);
}

/**
 * @brief Returns the number of days in a month.
 *
 * @param year Calendar year.
 * @param month Month from 1 to 12.
 * @return Number of days, or zero for an invalid month.
 *
 * @code
 * int days = cal_days_in_month(2028, 2);
 * @endcode
 */
inline int cal_days_in_month(int year, int month) {
  static constexpr int days[] = {
    31, 28, 31, 30, 31, 30,
    31, 31, 30, 31, 30, 31
  };

  if (month < 1 || month > 12) return 0;

  if (month == 2 && cal_is_leap_year(year)) {
    return 29;
  }

  return days[month - 1];
}

/**
 * @brief Returns the weekday of the first day of a month.
 *
 * Monday is zero and Sunday is six.
 *
 * @param year Calendar year.
 * @param month Month from 1 to 12.
 * @return Weekday index.
 *
 * @code
 * int weekday = cal_first_weekday(2026, 12);
 * @endcode
 */
inline int cal_first_weekday(int year, int month) {
  static constexpr int offsets[] = {
    0, 3, 2, 5, 0, 3,
    5, 1, 4, 6, 2, 4
  };

  int adjusted_year = year;

  if (month < 3) {
    adjusted_year--;
  }

  const int sunday_first = (
    adjusted_year +
    adjusted_year / 4 -
    adjusted_year / 100 +
    adjusted_year / 400 +
    offsets[month - 1] +
    1
  ) % 7;

  return (sunday_first + 6) % 7;
}

/**
 * @brief Adds centred Futural text to a drawing.
 *
 * @param destination Drawing receiving the text strokes.
 * @param value Text to generate.
 * @param height Capital-letter height.
 * @param center_x Horizontal centre position.
 * @param baseline_y Text baseline position.
 *
 * @code
 * cal_add_centered_text(
 *   drawing,
 *   "December 2026",
 *   10.0f,
 *   90.0f,
 *   14.0f
 * );
 * @endcode
 */
inline void cal_add_centered_text(
  geometry::drawing &destination,
  std::string_view value,
  float height,
  float center_x,
  float baseline_y
) {
  geometry::drawing text = geometry::fonts::make_text(
    value,
    height,
    0.0f,
    baseline_y
  );

  const geometry::bounds bounds =
    geometry::calculate_bounds(text);

  if (!bounds.valid) return;

  geometry::translate_strokes(
    text,
    center_x - (bounds.min_x + bounds.max_x) / 2.0f,
    0.0f
  );

  geometry::append_drawing(destination, text);
}

/**
 * @brief Generates a complete month calendar as vector strokes.
 *
 * The calendar starts on Monday and uses between four and six rows.
 * Day numbers are positioned at the top-left of their cells.
 *
 * @param year Calendar year.
 * @param month Month from 1 to 12.
 * @return Generated calendar drawing.
 *
 * @code
 * geometry::drawing calendar = cal_make_calendar(2026, 12);
 * @endcode
 */
inline geometry::drawing cal_make_calendar(
  int year,
  int month
) {
  geometry::drawing result;

  if (year < 1 || year > 9999) return result;
  if (month < 1 || month > 12) return result;

  static constexpr const char *months[] = {
    "January", "February", "March",
    "April", "May", "June",
    "July", "August", "September",
    "October", "November", "December"
  };

  static constexpr const char *weekdays[] = {
    "MON", "TUE", "WED", "THU",
    "FRI", "SAT", "SUN"
  };

  constexpr float calendar_width = 180.0f;
  constexpr float grid_top = 34.0f;
  constexpr float grid_height = 156.0f;

  const int days = cal_days_in_month(year, month);
  const int first_day = cal_first_weekday(year, month);

  const int weeks = (first_day + days + 6) / 7;

  const float cell_width = calendar_width / 7.0f;
  const float cell_height = grid_height / weeks;

  // Month and year heading.
  char heading[32];

  std::snprintf(
    heading,
    sizeof(heading),
    "%s %d",
    months[month - 1],
    year
  );

  cal_add_centered_text(
    result,
    heading,
    10.0f,
    calendar_width / 2.0f,
    13.0f
  );

  // Weekday headings.
  for (int column = 0; column < 7; column++) {
    cal_add_centered_text(
      result,
      weekdays[column],
      5.5f,
      (column + 0.5f) * cell_width,
      29.0f
    );
  }

  // Vertical grid lines.
  for (int column = 0; column <= 7; column++) {
    const float x = column * cell_width;

    result.push_back(
      geometry::make_line(
        {x, grid_top},
        {x, grid_top + grid_height}
      )
    );
  }

  // Horizontal grid lines.
  for (int row = 0; row <= weeks; row++) {
    const float y = grid_top + row * cell_height;

    result.push_back(
      geometry::make_line(
        {0.0f, y},
        {calendar_width, y}
      )
    );
  }

  // Day numbers.
  for (int day = 1; day <= days; day++) {
    const int index = first_day + day - 1;

    const int column = index % 7;
    const int row = index / 7;

    char number[4];

    std::snprintf(
      number,
      sizeof(number),
      "%d",
      day
    );

    const float x = column * cell_width + 2.0f;
    const float y = grid_top + row * cell_height + 8.0f;

    geometry::drawing label = geometry::fonts::make_text(
      number,
      6.0f,
      x,
      y
    );

    geometry::append_drawing(result, label);
  }

  Serial.printf("Calendar: %d days, %d weeks\n", days, weeks);
  Serial.printf("Strokes: %u\n", (unsigned)result.size());

  const geometry::bounds bounds =
    geometry::calculate_bounds(result);

  Serial.printf(
    "Bounds: %.2f, %.2f -> %.2f, %.2f\n",
    bounds.min_x,
    bounds.min_y,
    bounds.max_x,
    bounds.max_y
  );

  return result;
}

/**
 * @brief Generates the calendar and opens the scale page.
 *
 * @param event LVGL Confirm button click event.
 *
 * @code
 * lv_obj_add_event_cb(
 *   confirm,
 *   cal_confirm_event,
 *   LV_EVENT_CLICKED,
 *   data
 * );
 * @endcode
 */
inline void cal_confirm_event(lv_event_t *event) {
  auto *data = static_cast<cal_page_data *>(
    lv_event_get_user_data(event)
  );

  if (!data) return;

  const char *year_text = lv_textarea_get_text(data->year);
  const char *month_text = lv_textarea_get_text(data->month);

  char *year_end = nullptr;
  char *month_end = nullptr;

  const long year = std::strtol(year_text, &year_end, 10);
  const long month = std::strtol(month_text, &month_end, 10);

  if (year_end == year_text || *year_end != '\0') return;
  if (month_end == month_text || *month_end != '\0') return;

  if (year < 1 || year > 9999) return;
  if (month < 1 || month > 12) return;

  geometry::drawing calendar = cal_make_calendar(
    static_cast<int>(year),
    static_cast<int>(month)
  );

  if (calendar.empty()) return;

  state.pending_drawing = std::move(calendar);

  show_page(page::scale);
}

/**
 * @brief Frees calendar page state when the screen is deleted.
 *
 * @param event LVGL delete event.
 *
 * @code
 * lv_obj_add_event_cb(
 *   screen,
 *   cal_delete,
 *   LV_EVENT_DELETE,
 *   data
 * );
 * @endcode
 */
inline void cal_delete(lv_event_t *event) {
  auto *data = static_cast<cal_page_data *>(
    lv_event_get_user_data(event)
  );

  delete data;
}

/**
 * @brief Creates the calendar year and month input page.
 *
 * @return The newly created screen.
 *
 * @code
 * lv_obj_t *screen = create_cal();
 * lv_screen_load(screen);
 * @endcode
 */
inline lv_obj_t *create_cal() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  set_bg_color_to_black(screen);

  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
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

  auto *data = new cal_page_data{};

  lv_obj_add_event_cb(
    screen,
    cal_delete,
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
    32,
    32,
    &undo,
    page::templates
  );

  lv_obj_t *title = lv_label_create(header);

  lv_label_set_text(title, "Calendar");
  lv_obj_set_style_text_color(title, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_flex_grow(title, 1);
  lv_obj_set_style_text_align(title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

  // Main input area.
  lv_obj_t *bottom = lv_obj_create(screen);

  lv_obj_set_size(bottom, LV_PCT(100), 194);
  lv_obj_set_style_pad_all(bottom, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(bottom, 2, LV_PART_MAIN);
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

  // Year and month inputs.
  lv_obj_t *input_area = lv_obj_create(bottom);

  lv_obj_set_size(input_area, 152, 130);
  lv_obj_set_style_pad_all(input_area, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(input_area, 8, LV_PART_MAIN);
  lv_obj_set_style_border_width(input_area, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(input_area, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(input_area, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(input_area, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    input_area,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  // Year row.
  lv_obj_t *year_row = lv_obj_create(input_area);

  lv_obj_set_size(year_row, LV_PCT(100), 32);
  lv_obj_set_style_pad_all(year_row, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(year_row, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(year_row, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(year_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(year_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    year_row,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *year_label = lv_label_create(year_row);

  lv_label_set_text(year_label, "Year:");
  lv_obj_set_style_text_color(year_label, lv_color_white(), LV_PART_MAIN);

  data->year = lv_textarea_create(year_row);

  lv_obj_set_size(data->year, 88, 30);
  lv_textarea_set_one_line(data->year, true);
  lv_textarea_set_text(data->year, "2026");
  lv_textarea_set_max_length(data->year, 4);
  lv_textarea_set_accepted_chars(data->year, "0123456789");

  // Month row.
  lv_obj_t *month_row = lv_obj_create(input_area);

  lv_obj_set_size(month_row, LV_PCT(100), 32);
  lv_obj_set_style_pad_all(month_row, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(month_row, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(month_row, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_set_layout(month_row, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(month_row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    month_row,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *month_label = lv_label_create(month_row);

  lv_label_set_text(month_label, "Month:");
  lv_obj_set_style_text_color(month_label, lv_color_white(), LV_PART_MAIN);

  data->month = lv_textarea_create(month_row);

  lv_obj_set_size(data->month, 88, 30);
  lv_textarea_set_one_line(data->month, true);
  lv_textarea_set_text(data->month, "12");
  lv_textarea_set_max_length(data->month, 2);
  lv_textarea_set_accepted_chars(data->month, "0123456789");

  // Input styling.
  lv_obj_t *inputs[] = {
    data->year,
    data->month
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

  // Cursor blinking.
  lv_textarea_set_cursor_click_pos(data->year, true);
  lv_textarea_set_cursor_click_pos(data->month, true);

  lv_textarea_set_cursor_pos(
    data->year,
    LV_TEXTAREA_CURSOR_LAST
  );

  lv_textarea_set_cursor_pos(
    data->month,
    LV_TEXTAREA_CURSOR_LAST
  );

  // Confirm button.
  lv_obj_t *confirm = lv_button_create(input_area);

  lv_obj_set_size(confirm, LV_PCT(100), 30);

  lv_obj_t *confirm_label = lv_label_create(confirm);

  lv_label_set_text(confirm_label, "Confirm");
  lv_obj_center(confirm_label);

  set_bg_color_to_white(confirm);

  lv_obj_add_event_cb(
    confirm,
    cal_confirm_event,
    LV_EVENT_CLICKED,
    data
  );

  // Numeric keyboard.
  // Create the shared numeric keypad.
  data->numpad = make_numpad(
    bottom,
    data->year,
    160,
    130
  );

  // Register the month textarea.
  numpad_attach_textarea(
    data->numpad,
    data->month
  );

  // lv_obj_set_size(data->keyboard, 160, 130);

  // Switch keyboard input when a field is selected.
  // lv_obj_add_event_cb(
  //   data->year,
  //   cal_select_input,
  //   LV_EVENT_CLICKED,
  //   data->keyboard
  // );

  // lv_obj_add_event_cb(
  //   data->month,
  //   cal_select_input,
  //   LV_EVENT_CLICKED,
  //   data->keyboard
  // );

  // lv_textarea_set_cursor_pos(
  //   data->year,
  //   LV_TEXTAREA_CURSOR_LAST
  // );

  // lv_textarea_set_cursor_pos(
  //   data->month,
  //   LV_TEXTAREA_CURSOR_LAST
  // );

  lv_obj_add_state(data->year, LV_STATE_FOCUSED);

  return screen;
}
