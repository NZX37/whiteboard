#pragma once

#include <lvgl.h>
#include "../ui/keyboard.hpp"
#include "../geometry/geometry.hpp"
#include "../geometry/text.hpp"

/**
 * @brief Converts entered text into Futural strokes and opens calibration.
 *
 * @param event LVGL keyboard event.
 */
inline void text_enter_event(lv_event_t *event) {
  auto *textarea = static_cast<lv_obj_t *>(
    lv_event_get_user_data(event)
  );

  state.pending_drawing = geometry::fonts::make_text(
    lv_textarea_get_text(textarea),
    20.0f
  );

  Serial.printf("Generated %u strokes\n", static_cast<unsigned>(state.pending_drawing.size()));

  show_page(page::scale);
}

/**
 * @brief Creates the text input page with an on-screen keyboard.
 *
 * @return The newly created screen.
 *
 * @code
 * lv_obj_t *screen = create_text();
 * lv_screen_load(screen);
 * @endcode
 */
inline lv_obj_t *create_text() {
  lv_obj_t *screen = lv_obj_create(nullptr);

  set_bg_color_to_black(screen);
  lv_obj_set_style_border_width(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);

  // Header
  lv_obj_t *back = make_back_btn(
    screen,
    32,
    32,
    &undo,
    page::templates
  );

  lv_obj_add_flag(back, LV_OBJ_FLAG_IGNORE_LAYOUT);
  lv_obj_align(back, LV_ALIGN_TOP_LEFT, 1, 1);

  lv_obj_t *title = lv_label_create(screen);
  lv_label_set_text(title, "Text");
  lv_obj_set_style_text_color(title, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);
  lv_obj_align(title, LV_ALIGN_TOP_LEFT, 40, 7);

  // Text input
  lv_obj_t *textarea = lv_textarea_create(screen);

  lv_obj_set_style_bg_opa(
    textarea,
    LV_OPA_TRANSP,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_side(
    textarea,
    LV_BORDER_SIDE_LEFT,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_width(
    textarea,
    2,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_border_color(
    textarea,
    lv_color_white(),
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_set_style_anim_time(
    textarea,
    500,
    LV_PART_CURSOR | LV_STATE_FOCUSED
  );

  lv_obj_add_state(textarea, LV_STATE_FOCUSED);
  // lv_obj_add_state(textarea, LV_STATE_FOCUSED);

  lv_obj_set_size(textarea, 318, 32);
  lv_obj_align(textarea, LV_ALIGN_TOP_LEFT, 1, 40);

  lv_textarea_set_one_line(textarea, true);
  lv_textarea_set_placeholder_text(textarea, "Enter text here...");

  lv_obj_set_style_bg_color(textarea, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(textarea, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_text_color(textarea, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_color(textarea, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(textarea, 1, LV_PART_MAIN);
  lv_obj_set_style_radius(textarea, 0, LV_PART_MAIN);

  lv_obj_t *keyboard = make_text_keyboard(
    screen,
    textarea,
    146
  );

  lv_obj_add_event_cb(
    keyboard,
    text_enter_event,
    LV_EVENT_READY,
    textarea
  );

  return screen;
}