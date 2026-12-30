
#pragma once

#include <lvgl.h>
#include <string.h>

struct text_keyboard_data {
  lv_obj_t *textarea;
  bool uppercase;
};

static const char *text_keyboard_upper[] = {
  "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P",
  "\n",
  "A", "S", "D", "F", "G", "H", "J", "K", "L",
  "\n",
  "SHIFT", "Z", "X", "C", "V", "B", "N", "M", "DEL",
  "\n",
  "OTHERS", "SPACE", "ENTER",
  ""
};

static const char *text_keyboard_lower[] = {
  "q", "w", "e", "r", "t", "y", "u", "i", "o", "p",
  "\n",
  "a", "s", "d", "f", "g", "h", "j", "k", "l",
  "\n",
  "SHIFT", "z", "x", "c", "v", "b", "n", "m", "DEL",
  "\n",
  "OTHERS", "SPACE", "ENTER",
  ""
};

static const char *text_keyboard_symbols[] = {
  "1", "2", "3", "4", "5", "6", "7", "8", "9", "0",
  "\n",
  "!", "@", "#", "$", "%", "^", "&", "*", "(", ")",
  "\n",
  "-", "_", "=", "+", "[", "]", "{", "}", "<", ">",
  "\n",
  "ABC", ",", ".", "?", "/", "LEFT", "RIGHT", "DEL",
  ""
};

/**
 * @brief Applies a keyboard map and its button-width control map.
 *
 * @param keyboard The button matrix to configure.
 * @param map The keyboard layout.
 * @param button_count Number of actual buttons, excluding row breaks.
 * @param qwerty Whether to apply QWERTY-specific button widths.
 *
 * @return Nothing.
 *
 * @code
 * text_keyboard_apply_map(keyboard, text_keyboard_upper, 31, true);
 * @endcode
 */
inline void text_keyboard_apply_map(
  lv_obj_t *keyboard,
  const char *map[],
  uint32_t button_count,
  bool qwerty
) {
  lv_buttonmatrix_ctrl_t *ctrl_map =
    static_cast<lv_buttonmatrix_ctrl_t *>(
      lv_malloc(sizeof(lv_buttonmatrix_ctrl_t) * button_count)
    );

  if (ctrl_map == nullptr) return;

  for (uint32_t i = 0; i < button_count; i++) {
    ctrl_map[i] = LV_BUTTONMATRIX_CTRL_NONE;
  }

  if (qwerty) {
    ctrl_map[19] = LV_BUTTONMATRIX_CTRL_WIDTH_2; // SHIFT
    ctrl_map[27] = LV_BUTTONMATRIX_CTRL_WIDTH_2; // DEL
    ctrl_map[28] = LV_BUTTONMATRIX_CTRL_WIDTH_2; // OTHERS
    ctrl_map[29] = LV_BUTTONMATRIX_CTRL_WIDTH_6; // SPACE
    ctrl_map[30] = LV_BUTTONMATRIX_CTRL_WIDTH_2; // ENTER
  }

  lv_buttonmatrix_set_map(keyboard, map);
  lv_buttonmatrix_set_ctrl_map(keyboard, ctrl_map);

  lv_free(ctrl_map);
}

/**
 * @brief Handles presses on the custom text keyboard.
 *
 * @param e The LVGL event.
 *
 * @return Nothing.
 *
 * @code
 * lv_obj_add_event_cb(
 *   keyboard,
 *   text_keyboard_event,
 *   LV_EVENT_VALUE_CHANGED,
 *   data
 * );
 * @endcode
 */
inline void text_keyboard_event(lv_event_t *e) {
  lv_obj_t *keyboard = static_cast<lv_obj_t*>(lv_event_get_target(e));

  auto *data = static_cast<text_keyboard_data *>(
    lv_event_get_user_data(e)
  );

  if (data == nullptr || data->textarea == nullptr) return;

  uint32_t id = lv_buttonmatrix_get_selected_button(keyboard);

  if (id == LV_BUTTONMATRIX_BUTTON_NONE) return;

  const char *key = lv_buttonmatrix_get_button_text(keyboard, id);

  if (key == nullptr) return;

  if (strcmp(key, "SHIFT") == 0) {
    data->uppercase = !data->uppercase;

    text_keyboard_apply_map(
      keyboard,
      data->uppercase ? text_keyboard_upper : text_keyboard_lower,
      31,
      true
    );
  }
  else if (strcmp(key, "OTHERS") == 0) {
    text_keyboard_apply_map(
      keyboard,
      text_keyboard_symbols,
      38,
      false
    );
  }
  else if (strcmp(key, "ABC") == 0) {
    data->uppercase = true;

    text_keyboard_apply_map(
      keyboard,
      text_keyboard_upper,
      31,
      true
    );
  }
  else if (strcmp(key, "SPACE") == 0) {
    lv_textarea_add_text(data->textarea, " ");
  }
  else if (strcmp(key, "ENTER") == 0) {
    // lv_textarea_add_text(data->textarea, "\n");
    // lv_event_send(keyboard, LV_EVENT_READY, nullptr);
    lv_obj_send_event(keyboard, LV_EVENT_READY, nullptr);
  }
  else if (strcmp(key, "DEL") == 0) {
    lv_textarea_delete_char(data->textarea);
  }
  else if (strcmp(key, "LEFT") == 0) {
    lv_textarea_cursor_left(data->textarea);
  }
  else if (strcmp(key, "RIGHT") == 0) {
    lv_textarea_cursor_right(data->textarea);
  }
  else {
    lv_textarea_add_text(data->textarea, key);
  }
}

/**
 * @brief Frees the keyboard's associated data when it is deleted.
 *
 * @param e The LVGL delete event.
 *
 * @return Nothing.
 *
 * @code
 * lv_obj_add_event_cb(
 *   keyboard,
 *   text_keyboard_delete,
 *   LV_EVENT_DELETE,
 *   data
 * );
 * @endcode
 */
inline void text_keyboard_delete(lv_event_t *e) {
  auto *data = static_cast<text_keyboard_data *>(
    lv_event_get_user_data(e)
  );

  if (data != nullptr) {
    lv_free(data);
  }
}

/**
 * @brief Creates a reusable custom text keyboard.
 *
 * @param parent Parent object.
 * @param textarea Text area that receives keyboard input.
 * @param height Keyboard height in pixels.
 *
 * @return The created keyboard.
 *
 * @code
 * lv_obj_t *keyboard = make_text_keyboard(screen, textarea, 146);
 * @endcode
 */
inline lv_obj_t *make_text_keyboard(
  lv_obj_t *parent,
  lv_obj_t *textarea,
  int height = 146
) {
  auto *data = static_cast<text_keyboard_data *>(
    lv_malloc(sizeof(text_keyboard_data))
  );

  if (data == nullptr) return nullptr;

  data->textarea = textarea;
  data->uppercase = true;

  lv_obj_t *keyboard = lv_buttonmatrix_create(parent);

  lv_obj_set_size(keyboard, 320, height);
  lv_obj_align(keyboard, LV_ALIGN_BOTTOM_MID, 0, 0);

  text_keyboard_apply_map(
    keyboard,
    text_keyboard_upper,
    31,
    true
  );

  lv_obj_add_event_cb(
    keyboard,
    text_keyboard_event,
    LV_EVENT_VALUE_CHANGED,
    data
  );

  lv_obj_add_event_cb(
    keyboard,
    text_keyboard_delete,
    LV_EVENT_DELETE,
    data
  );

  // Keyboard styling
  lv_obj_set_style_bg_color(keyboard, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(keyboard, LV_OPA_COVER, LV_PART_MAIN);

  lv_obj_set_style_bg_color(keyboard, lv_color_black(), LV_PART_ITEMS);
  lv_obj_set_style_text_color(keyboard, lv_color_white(), LV_PART_ITEMS);
  lv_obj_set_style_border_color(keyboard, lv_color_white(), LV_PART_ITEMS);
  lv_obj_set_style_border_width(keyboard, 1, LV_PART_ITEMS);
  lv_obj_set_style_radius(keyboard, 0, LV_PART_ITEMS);

  // Remove keyboard padding and spacing
  lv_obj_set_style_pad_all(keyboard, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(keyboard, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(keyboard, 0, LV_PART_MAIN);

  // Remove individual button padding and margins
  lv_obj_set_style_pad_all(keyboard, 0, LV_PART_ITEMS);
  lv_obj_set_style_margin_all(keyboard, 0, LV_PART_ITEMS);
  lv_obj_set_style_border_width(keyboard, 1, LV_PART_ITEMS);
  lv_obj_set_style_radius(keyboard, 0, LV_PART_ITEMS);

  return keyboard;
}
