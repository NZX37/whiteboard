#pragma once

#include <lvgl.h>

namespace drawing_page {

struct page_data {
  lv_obj_t *start_button;
  lv_obj_t *active_title;
  lv_obj_t *pause_button;
  lv_obj_t *pause_label;
  lv_obj_t *back_btn;
};

inline void start_event(lv_event_t *event) {
  auto *data = static_cast<page_data *>(lv_event_get_user_data(event));
  if (!data) return;

  state.is_paused = false;
  lv_obj_add_flag(data->start_button, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(data->active_title, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(data->pause_button, LV_OBJ_FLAG_HIDDEN);

  // Once drawing has started, the back button asks for leave confirmation
  // before navigating away, reusing the same popup as the erase page.
  lv_obj_remove_event_cb(data->back_btn, nav_back_event);
  lv_obj_add_event_cb(
    data->back_btn,
    open_leave_modal,
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(page::scale)));
}

inline void toggle_pause_event(lv_event_t *event) {
  auto *data = static_cast<page_data *>(lv_event_get_user_data(event));
  if (!data) return;

  state.is_paused = !state.is_paused;

  lv_label_set_text(
    data->pause_label,
    state.is_paused ? "Resume" : "Pause"
  );
  lv_label_set_text(
    data->active_title,
    state.is_paused ? "Paused" : "Drawing..."
  );
}

inline void delete_page_data_event(lv_event_t *event) {
  auto *data = static_cast<page_data *>(lv_event_get_user_data(event));
  delete data;
}

} // namespace drawing_page

inline lv_obj_t *create_drawing() {
  using namespace drawing_page;

  state.is_paused = false;

  lv_obj_t *screen = lv_obj_create(nullptr);
  set_bg_color_to_black(screen);
  lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
  lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    screen,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_START
  );
  lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  auto *data = new page_data{};
  lv_obj_add_event_cb(
    screen,
    delete_page_data_event,
    LV_EVENT_DELETE,
    data
  );

  // Header with Back, Pause, and progress.
  lv_obj_t *header = lv_obj_create(screen);
  set_bg_color_to_black(header);
  lv_obj_set_size(header, LV_PCT(100), 32);
  lv_obj_set_style_pad_all(header, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(header, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(header, LV_OPA_TRANSP, LV_PART_MAIN);
  lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    header,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  data->back_btn = make_back_btn(header, 64, 24, "Back", page::scale);

  data->pause_button = make_control_btn_base(header, 64, 24);
  lv_obj_set_style_border_width(data->pause_button, 0, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(data->pause_button, 0, LV_PART_MAIN);
  lv_obj_add_flag(data->pause_button, LV_OBJ_FLAG_HIDDEN);

  data->pause_label = lv_label_create(data->pause_button);
  lv_label_set_text(data->pause_label, "Pause");
  lv_obj_set_style_text_font(
    data->pause_label,
    &lv_font_montserrat_16,
    LV_PART_MAIN
  );
  lv_obj_center(data->pause_label);
  lv_obj_add_event_cb(
    data->pause_button,
    toggle_pause_event,
    LV_EVENT_CLICKED,
    data
  );

  lv_obj_t *progress = lv_label_create(header);
  lv_label_set_text(progress, "Progress: 0%");
  lv_obj_set_style_text_font(progress, &lv_font_montserrat_16, LV_PART_MAIN);
  lv_obj_set_flex_grow(progress, 1);
  lv_obj_set_style_text_align(progress, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN);

  // Start button or active drawing title.
  lv_obj_t *action_area = lv_obj_create(screen);
  set_bg_color_to_black(action_area);
  lv_obj_set_size(action_area, LV_PCT(100), 48);
  lv_obj_set_style_pad_all(action_area, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(action_area, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(action_area, LV_OPA_TRANSP, LV_PART_MAIN);
  lv_obj_set_flex_flow(action_area, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    action_area,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  data->start_button = make_control_btn_base(
    action_area,
    LV_PCT(100),
    32
  );

  lv_obj_t *start_label = lv_label_create(data->start_button);
  lv_label_set_text(start_label, "Start");
  lv_obj_set_style_text_font(start_label, &lv_font_montserrat_16, LV_PART_MAIN);
  lv_obj_center(start_label);
  lv_obj_add_event_cb(
    data->start_button,
    start_event,
    LV_EVENT_CLICKED,
    data
  );

  data->active_title = lv_label_create(action_area);
  lv_label_set_text(data->active_title, "Drawing...");
  lv_obj_set_style_text_font(
    data->active_title,
    &lv_font_montserrat_48,
    LV_PART_MAIN
  );
  lv_obj_add_flag(data->active_title, LV_OBJ_FLAG_HIDDEN);

  // The canvas contains only the requested drawing; no decorative shape is added.
  lv_obj_t *canvas = lv_obj_create(screen);
  lv_obj_set_size(canvas, LV_PCT(100), 0);
  lv_obj_set_flex_grow(canvas, 1);
  lv_obj_set_style_margin_top(canvas, 8, LV_PART_MAIN);
  lv_obj_set_style_pad_all(canvas, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_color(canvas, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(canvas, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_color(canvas, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(canvas, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(canvas, 0, LV_PART_MAIN);
  lv_obj_clear_flag(canvas, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_update_layout(screen);
  render_drawing(
    canvas,
    state.pending_drawing,
    lv_color_hex(0x555555)
  );

  return screen;
}
