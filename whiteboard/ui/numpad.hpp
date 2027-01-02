#pragma once

#include <lvgl.h>
#include <cstring>

/**
 * @brief Stores the currently selected textarea for a numpad.
 *
 * @param active_textarea Textarea receiving numpad input.
 *
 * @code
 * numpad_data *numpad = make_numpad(parent, textarea, 100, 110);
 * @endcode
 */
struct numpad_data {
  lv_obj_t *active_textarea;
  lv_obj_t *container;
};

/**
 * @brief Handles clicks on numpad buttons.
 *
 * @param e LVGL click event.
 *
 * @code
 * lv_obj_add_event_cb(
 *   button,
 *   numpad_button_event,
 *   LV_EVENT_CLICKED,
 *   data
 * );
 * @endcode
 */
inline void numpad_button_event(lv_event_t *e) {
  auto *data = static_cast<numpad_data *>(
    lv_event_get_user_data(e)
  );

  if (!data || !data->active_textarea) return;

  lv_obj_t *button = static_cast<lv_obj_t*>(lv_event_get_target(e));
  lv_obj_t *label = lv_obj_get_child(button, 0);

  if (!label) return;

  const char *key = lv_label_get_text(label);

  if (key[0] == 'D') {
    lv_textarea_delete_char(data->active_textarea);
  } else if (
    (key[0] >= '0' && key[0] <= '9') ||
    (key[0] == '.' && key[1] == '\0')
  ) {
    if (key[0] == '.') {
      const char *text = lv_textarea_get_text(data->active_textarea);

      // Prevent multiple decimal points.
      if (strchr(text, '.')) return;
    }

    lv_textarea_add_char(data->active_textarea, key[0]);
  }
}

/**
 * @brief Selects the textarea that receives numpad input.
 *
 * @param e LVGL click event.
 *
 * @code
 * numpad_attach_textarea(numpad, textarea);
 * @endcode
 */
inline void numpad_select_textarea_event(lv_event_t *e) {
  auto *data = static_cast<numpad_data *>(
    lv_event_get_user_data(e)
  );

  if (!data) return;

  lv_obj_t *textarea = static_cast<lv_obj_t*>(lv_event_get_target(e));

  if (data->active_textarea) {
    lv_obj_clear_state(
      data->active_textarea,
      LV_STATE_FOCUSED
    );
  }

  data->active_textarea = textarea;

  lv_obj_add_state(textarea, LV_STATE_FOCUSED);
}

/**
 * @brief Applies the standard blinking cursor style to a textarea.
 *
 * @param textarea Textarea to style.
 *
 * @code
 * numpad_style_textarea(data->year);
 * @endcode
 */
inline void numpad_style_textarea(lv_obj_t *textarea) {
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
}

/**
 * @brief Registers a textarea as an input for the numpad.
 *
 * @param data Numpad state.
 * @param textarea Textarea to register.
 *
 * @code
 * numpad_attach_textarea(numpad, angle_input);
 * numpad_attach_textarea(numpad, ratio_input);
 * @endcode
 */
inline void numpad_attach_textarea(
  numpad_data *data,
  lv_obj_t *textarea
) {
  if (!data || !textarea) return;

  numpad_style_textarea(textarea);

  lv_obj_add_event_cb(
    textarea,
    numpad_select_textarea_event,
    LV_EVENT_CLICKED,
    data
  );
}

/**
 * @brief Frees numpad state when its container is deleted.
 *
 * @param e LVGL delete event.
 *
 * @code
 * lv_obj_add_event_cb(
 *   container,
 *   numpad_delete,
 *   LV_EVENT_DELETE,
 *   data
 * );
 * @endcode
 */
inline void numpad_delete(lv_event_t *e) {
  auto *data = static_cast<numpad_data *>(
    lv_event_get_user_data(e)
  );

  lv_free(data);
}

/**
 * @brief Creates a numeric keypad containing digits and delete.
 *
 * The keypad uses a 3-column, 4-row grid:
 *
 *     1 2 3
 *     4 5 6
 *     7 8 9
 *       0 DEL
 *
 * @param parent Parent object.
 * @param initial_textarea Initially selected textarea.
 * @param width Keypad width.
 * @param height Keypad height.
 * @return Numpad state, or nullptr if allocation fails.
 *
 * @code
 * numpad_data *numpad = make_numpad(
 *   parent,
 *   angle_input,
 *   100,
 *   110
 * );
 * @endcode
 */
inline numpad_data *make_numpad(
  lv_obj_t *parent,
  lv_obj_t *initial_textarea,
  int width,
  int height
) {
  if (!parent || !initial_textarea) return nullptr;

  auto *data = static_cast<numpad_data *>(
    lv_malloc(sizeof(numpad_data))
  );

  if (!data) return nullptr;

  data->active_textarea = initial_textarea;

  data->container = lv_obj_create(parent);
  lv_obj_t *container = data->container;

  lv_obj_set_size(container, width, height);

  lv_obj_set_style_pad_all(container, 2, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(container, 2, LV_PART_MAIN);
  lv_obj_set_style_border_width(container, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(container, LV_OPA_TRANSP, LV_PART_MAIN);

  static int32_t columns[] = {
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  static int32_t rows[] = {
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST
  };

  lv_obj_set_layout(container, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(container, columns, rows);

  static const char *keys[] = {
    "1", "2", "3",
    "4", "5", "6",
    "7", "8", "9",
    ".", "0", "DEL"
  };

  for (int i = 0; i < 12; i++) {
    if (keys[i][0] == '\0') continue;

    lv_obj_t *button = lv_button_create(container);

    lv_obj_set_grid_cell(
      button,
      LV_GRID_ALIGN_STRETCH,
      i % 3,
      1,
      LV_GRID_ALIGN_STRETCH,
      i / 3,
      1
    );

    lv_obj_set_style_radius(button, 2, LV_PART_MAIN);
    lv_obj_set_style_bg_color(
      button,
      lv_color_white(),
      0
    );

    lv_obj_t *label = lv_label_create(button);

    lv_label_set_text(label, keys[i]);

    lv_obj_set_style_text_color(
      label,
      lv_color_black(),
      0
    );

    lv_obj_center(label);

    lv_obj_add_event_cb(
      button,
      numpad_button_event,
      LV_EVENT_CLICKED,
      data
    );
  }

  numpad_attach_textarea(data, initial_textarea);

  lv_obj_add_event_cb(
    container,
    numpad_delete,
    LV_EVENT_DELETE,
    data
  );

  return data;
}
