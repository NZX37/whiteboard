#pragma once

#include <lvgl.h>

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

  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(screen, 0, 0);
  lv_obj_set_style_pad_all(screen, 0, 0);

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
  lv_obj_set_style_text_color(title, lv_color_white(), 0);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_16, 0);
  lv_obj_align(title, LV_ALIGN_TOP_LEFT, 40, 7);

  // Text input
  lv_obj_t *textarea = lv_textarea_create(screen);

  lv_obj_set_size(textarea, 318, 32);
  lv_obj_align(textarea, LV_ALIGN_TOP_LEFT, 1, 40);

  lv_textarea_set_one_line(textarea, true);
  lv_textarea_set_placeholder_text(textarea, "Enter text here...");

  lv_obj_set_style_bg_color(textarea, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(textarea, LV_OPA_COVER, 0);
  lv_obj_set_style_text_color(textarea, lv_color_white(), 0);
  lv_obj_set_style_border_color(textarea, lv_color_white(), 0);
  lv_obj_set_style_border_width(textarea, 1, 0);
  lv_obj_set_style_radius(textarea, 0, 0);

  // Built-in keyboard
  lv_obj_t *keyboard = lv_keyboard_create(screen);

  lv_keyboard_set_mode(keyboard, LV_KEYBOARD_MODE_TEXT_UPPER);
  lv_keyboard_set_textarea(keyboard, textarea);

  lv_obj_set_size(keyboard, 320, 146);
  lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);

  // Keyboard styling
  lv_obj_set_style_bg_color(keyboard, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(keyboard, LV_OPA_COVER, LV_PART_MAIN);

  lv_obj_set_style_bg_color(keyboard, lv_color_black(), LV_PART_ITEMS);
  lv_obj_set_style_text_color(keyboard, lv_color_white(), LV_PART_ITEMS);
  lv_obj_set_style_border_color(keyboard, lv_color_white(), LV_PART_ITEMS);
  lv_obj_set_style_border_width(keyboard, 1, LV_PART_ITEMS);
  lv_obj_set_style_radius(keyboard, 0, LV_PART_ITEMS);

  return screen;
}