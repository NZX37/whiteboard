#pragma once

#include <lvgl.h>

/**
 * @brief Creates the drawing source selection page.
 *
 * @return Pointer to the created screen.
 *
 * @code
 * show_page(page::draw);
 * @endcode
 */
inline lv_obj_t *create_draw() {
  lv_obj_t *screen = lv_obj_create(NULL);
  set_bg_color_to_black(screen);

  lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    screen,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(screen, 0, LV_PART_MAIN);
  lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  // Left panel
  lv_obj_t *left = lv_obj_create(screen);
  lv_obj_set_size(left, LV_PCT(26), LV_PCT(100));
  lv_obj_set_flex_flow(left, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    left,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_set_style_bg_color(left, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_border_color(left, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(left, 1, LV_PART_MAIN);
  lv_obj_set_style_border_side(left, LV_BORDER_SIDE_RIGHT, LV_PART_MAIN);
  lv_obj_set_style_pad_all(left, 4, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(left, 4, LV_PART_MAIN);

  make_back_btn(left, 74, 24, "Back", page::home);

  lv_obj_t *recent_btn = lv_btn_create(left);
  lv_obj_set_width(recent_btn, LV_PCT(100));
  lv_obj_set_flex_grow(recent_btn, 1);
  lv_obj_set_style_bg_color(recent_btn, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_shadow_width(recent_btn, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(recent_btn, 0, LV_PART_MAIN);

  lv_obj_set_flex_flow(recent_btn, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    recent_btn,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  make_icon(recent_btn, &recents, 64);

  lv_obj_t *recent_label = lv_label_create(recent_btn);
  lv_label_set_text(recent_label, "Recents");
  lv_obj_set_style_text_font(recent_label, &lv_font_montserrat_16, LV_PART_MAIN);

  // Right panel
  lv_obj_t *right = lv_obj_create(screen);
  lv_obj_set_size(right, LV_PCT(74), LV_PCT(100));
  lv_obj_set_flex_flow(right, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    right,
    LV_FLEX_ALIGN_START,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_set_style_bg_color(right, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_border_width(right, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(right, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(right, 0, LV_PART_MAIN);

  // Templates
  lv_obj_t *template_btn = lv_btn_create(right);
  lv_obj_set_width(template_btn, LV_PCT(100));
  lv_obj_set_flex_grow(template_btn, 1);
  lv_obj_set_style_bg_color(template_btn, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_shadow_width(template_btn, 0, LV_PART_MAIN);
  lv_obj_set_style_border_color(template_btn, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(template_btn, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(template_btn, 0, LV_PART_MAIN);
  lv_obj_set_flex_flow(template_btn, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    template_btn,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );
  make_icon(template_btn, &templates, 64);

  lv_obj_add_event_cb(
    template_btn,
    back_button_event,
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(page::templates))
  );

  lv_obj_t *template_label = lv_label_create(template_btn);
  lv_label_set_text(template_label, "Use templates");
  lv_obj_set_style_text_font(template_label, &lv_font_montserrat_16, LV_PART_MAIN);

  // Upload
  lv_obj_t *upload_btn = lv_btn_create(right);
  lv_obj_set_width(upload_btn, LV_PCT(100));
  lv_obj_set_flex_grow(upload_btn, 1);
  lv_obj_set_style_bg_color(upload_btn, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_shadow_width(upload_btn, 0, LV_PART_MAIN);
  lv_obj_set_style_border_color(upload_btn, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(upload_btn, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(upload_btn, 0, LV_PART_MAIN);

  lv_obj_set_flex_flow(upload_btn, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(
    upload_btn,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  make_icon(upload_btn, &upload, 64);

  lv_obj_t *upload_label = lv_label_create(upload_btn);
  lv_label_set_text(upload_label, "Send from PC");
  lv_obj_set_style_text_font(upload_label, &lv_font_montserrat_16, LV_PART_MAIN);

  return screen;
}