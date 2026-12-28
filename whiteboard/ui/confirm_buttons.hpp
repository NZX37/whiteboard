#pragma once

// #include "ui/nav_buttons.hpp"
// #include "ui/control_buttons.hpp"

/**
 * @brief Navigates to the destination page after leave confirmation.
 *
 * @param e LVGL click event containing the destination page in user data.
 *
 * @code
 * lv_obj_add_event_cb(
 *   confirm_btn,
 *   back_button_event_with_popup,
 *   LV_EVENT_CLICKED,
 *   reinterpret_cast<void *>(static_cast<uintptr_t>(page::home))
 * );
 * @endcode
 */
inline void back_button_event_with_popup(lv_event_t *e) {
  page target = static_cast<page>(
    reinterpret_cast<uintptr_t>(lv_event_get_user_data(e))
  );

  show_page(target);
}

/**
 * @brief Closes the confirmation modal without navigating.
 *
 * @param e LVGL click event containing the overlay pointer in user data.
 *
 * @code
 * lv_obj_add_event_cb(
 *   cancel_btn,
 *   close_modal,
 *   LV_EVENT_CLICKED,
 *   overlay
 * );
 * @endcode
 */
inline void close_modal(lv_event_t *e) {
  lv_obj_delete(
    static_cast<lv_obj_t *>(lv_event_get_user_data(e))
  );
}

/**
 * @brief Opens a confirmation modal before leaving the current page.
 *
 * @param e LVGL click event containing the destination page in user data.
 *
 * @code
 * lv_obj_add_event_cb(
 *   leave_btn,
 *   open_leave_modal,
 *   LV_EVENT_CLICKED,
 *   reinterpret_cast<void *>(static_cast<uintptr_t>(page::home))
 * );
 * @endcode
 */
inline void open_leave_modal(lv_event_t *e) {
  page target = static_cast<page>(
    reinterpret_cast<uintptr_t>(lv_event_get_user_data(e))
  );

  lv_obj_t *screen = (lv_obj_get_screen(static_cast<lv_obj_t*>(lv_event_get_current_target(e))));
  lv_obj_t *dialog = make_modal(screen, 264, 128);
  set_bg_color_to_black(dialog);

  lv_obj_set_flex_flow(dialog, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    dialog,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_set_style_pad_all(dialog, 10, 0);
  lv_obj_set_style_pad_row(dialog, 12, 0);

  // Confirmation message
  lv_obj_t *label = lv_label_create(dialog);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_16, 0);
  lv_label_set_text(label, "All progress will be lost.\nAre you sure?");
  lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);

  // Button row
  lv_obj_t *buttons = lv_obj_create(dialog);
  lv_obj_set_size(buttons, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_style_bg_opa(buttons, LV_OPA_TRANSP, 0);
  lv_obj_set_style_border_width(buttons, 0, 0);
  lv_obj_set_style_pad_all(buttons, 0, 0);
  lv_obj_set_style_pad_column(buttons, 16, 0);
  lv_obj_set_flex_flow(buttons, LV_FLEX_FLOW_ROW);

  // Cancel button
  lv_obj_t *cancel_btn = make_control_btn(buttons, 104, 32, "Cancel");

  lv_obj_set_style_text_font(
    lv_obj_get_child(cancel_btn, 0),
    &lv_font_montserrat_16,
    0
  );

  lv_obj_add_event_cb(
    cancel_btn,
    close_modal,
    LV_EVENT_CLICKED,
    lv_obj_get_parent(dialog)
  );

  // Confirm button
  lv_obj_t *confirm_btn = lv_button_create(buttons);
  lv_obj_set_size(confirm_btn, 104, 32);

  lv_obj_set_style_bg_color(confirm_btn, lv_color_white(), 0);
  lv_obj_set_style_bg_opa(confirm_btn, LV_OPA_COVER, 0);
  lv_obj_set_style_border_width(confirm_btn, 0, 0);

  lv_obj_t *confirm_label = lv_label_create(confirm_btn);
  lv_label_set_text(confirm_label, "Yes, leave");
  lv_obj_set_style_text_font(confirm_label, &lv_font_montserrat_16, 0);
  lv_obj_set_style_text_color(confirm_label, lv_color_black(), 0);
  lv_obj_center(confirm_label);


  lv_obj_add_event_cb(
    confirm_btn,
    back_button_event_with_popup,
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(target))
  );
}

/**
 * @brief Creates a text navigation button requiring leave confirmation.
 *
 * @param parent Parent LVGL object.
 * @param w      Button width in pixels.
 * @param h      Button height in pixels.
 * @param text   Text displayed inside the button.
 * @param target Destination page after confirmation.
 * @return Pointer to the created button.
 *
 * @code
 * lv_obj_t *leave = make_back_btn_with_popup(
 *   screen, 64, 32, "Leave", page::home
 * );
 * @endcode
 */
inline lv_obj_t *make_back_btn_with_popup(
  lv_obj_t *parent,
  int w,
  int h,
  const char *text,
  page target
) {
  lv_obj_t *btn = make_control_btn(parent, w, h, text);

  lv_obj_set_style_text_font(
    lv_obj_get_child(btn, 0),
    &lv_font_montserrat_16,
    0
  );

  lv_obj_add_event_cb(
    btn,
    open_leave_modal,
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(target))
  );

  return btn;
}