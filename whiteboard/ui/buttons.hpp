/**
 * Creates a styled control button without content.

 * @code
 * lv_obj_t *button = make_control_btn_base(screen, 80, 40);
 * @endcode
 *
 * @param parent Parent LVGL object.
 * @param w      Button width in pixels.
 * @param h      Button height in pixels.
 *
 * @return Pointer to the created button.
 */
inline lv_obj_t *make_control_btn_base(
  lv_obj_t *parent,
  int w,
  int h
) {
  lv_obj_t *btn = lv_button_create(parent);

  lv_obj_set_size(btn, w, h);
  lv_obj_set_style_pad_all(btn, 0, 0);

  set_bg_color_to_black(btn);
  lv_obj_set_style_border_color(btn, lv_color_white(), 0);
  lv_obj_set_style_border_width(btn, 1, 0);

  return btn;
}

/**
 * Creates a styled control button containing a Lucide icon.

 * @code
 * lv_obj_t *button = make_control_btn(screen, 80, 40, &icon_image);
 * @endcode
 *
 * @param parent Parent LVGL object.
 * @param w      Button width in pixels.
 * @param h      Button height in pixels.
 * @param icon   LVGL image descriptor for the icon.
 *
 * @return Pointer to the created button.
 */
inline lv_obj_t *make_control_btn(
  lv_obj_t *parent,
  int w,
  int h,
  const lv_image_dsc_t *icon
) {
  lv_obj_t *btn = make_control_btn_base(parent, w, h);

  lv_obj_t *img = make_icon(btn, icon, std::min(w, h) - 2);
  lv_obj_center(img);

  return btn;
}

/**
 * Creates a styled control button containing a centred LVGL symbol.

 * @code
 * lv_obj_t *button = make_control_btn(screen, 80, 40, LV_SYMBOL_OK);
 * @endcode
 *
 * @param parent Parent LVGL object.
 * @param w      Button width in pixels.
 * @param h      Button height in pixels.
 * @param symbol LVGL symbol or text displayed inside the button.
 *
 * @return Pointer to the created button.
 */
inline lv_obj_t *make_control_btn(
  lv_obj_t *parent,
  int w,
  int h,
  const char *symbol
) {
  lv_obj_t *btn = make_control_btn_base(parent, w, h);

  lv_obj_t *label = lv_label_create(btn);
  lv_label_set_text(label, symbol);
  lv_obj_set_style_text_color(label, lv_color_white(), 0);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_28, 0);
  lv_obj_center(label);

  return btn;
}

/**
 * Creates a grid-aligned navigation button containing an icon and label.

 * @code
 * make_grid(screen, 2, 2);
 * lv_obj_t *button = make_btn(
 *   screen, 0, 0, &home_icon, "Home",
 *   &lv_font_montserrat_16, page::home
 * );
 * @endcode
 *
 * @param screen     Parent screen with a grid layout.
 * @param pos_x      Column index in the parent grid.
 * @param pos_y      Row index in the parent grid.
 * @param pic        Image descriptor for the button icon.
 * @param label_text Text displayed beneath the icon.
 * @param font       Font used for the button label.
 * @param target     Page to load when the button is clicked.
 *
 * @return The button.
 */
lv_obj_t *make_btn(
  lv_obj_t *screen, 
  int pos_x, 
  int pos_y, 
  const lv_image_dsc_t *pic, 
  const char *label_text, 
  const lv_font_t *font,
  page target
) {
  lv_obj_t *btn = lv_button_create(screen);

  set_bg_color_to_black(btn);
  lv_obj_set_style_radius(btn, 0, 0);

  lv_obj_set_grid_cell(
    btn,
    LV_GRID_ALIGN_STRETCH, pos_x, 1,
    LV_GRID_ALIGN_STRETCH, pos_y, 1
  );

  lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(
    btn,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER,
    LV_FLEX_ALIGN_CENTER
  );

  lv_obj_t *icon = make_icon(btn, pic, 80);
  // lv_image_create(btn);
  // lv_image_set_src(icon, pic);
  // lv_image_set_scale(icon, 160);
  // lv_obj_set_size(icon, 80, 80);
  // lv_obj_set_style_image_recolor(icon, lv_color_white(), 0);
  // lv_obj_set_style_image_recolor_opa(icon, LV_OPA_COVER, 0);

  lv_obj_t *label = lv_label_create(btn);
  lv_label_set_text(label, label_text);
  lv_obj_set_style_text_font(label, font, 0);

  // goes to page::target .hpp file thing yk
  lv_obj_add_event_cb(
    btn,
    [](lv_event_t *e) {
      Serial.println("click");

      page target = static_cast<page>(
        reinterpret_cast<uintptr_t>(lv_event_get_user_data(e))
      );
      show_page(target);
    },
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(target))
  );

  return btn;
}

/**
 * Navigates to the destination page stored in the button's user data.

 * This callback is registered automatically by make_back_btn().
 * @code
 * make_back_btn(screen, 48, 32, &back_icon, page::home);
 * @endcode
 *
 * @param e LVGL click event.
 */
inline void back_button_event(lv_event_t *e) {
  page target = static_cast<page>(
    reinterpret_cast<uintptr_t>(lv_event_get_user_data(e))
  );

  show_page(target);
}

/**
 * Creates a navigation button containing a Lucide icon.

 * @code
 * lv_obj_t *back = make_back_btn(
 *   screen, 48, 32, &back_icon, page::home
 * );
 * @endcode
 *
 * @param parent Parent LVGL object.
 * @param w      Button width in pixels.
 * @param h      Button height in pixels.
 * @param icon   LVGL image descriptor for the icon.
 * @param target Destination page.
 * @return Pointer to the created button.
 */
inline lv_obj_t *make_back_btn(
  lv_obj_t *parent,
  int w,
  int h,
  const lv_image_dsc_t *icon,
  page target
) {
  lv_obj_t *btn = make_control_btn(parent, w, h, icon);

  lv_obj_add_event_cb(
    btn,
    back_button_event,
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(target))
  );

  return btn;
}

/**
 * Creates a navigation button containing text.

 * @code
 * lv_obj_t *back = make_back_btn(
 *   screen, 64, 32, "Back", page::home
 * );
 * @endcode
 *
 * @param parent Parent LVGL object.
 * @param w      Button width in pixels.
 * @param h      Button height in pixels.
 * @param text   Text displayed inside the button.
 * @param target Destination page.
 * @return Pointer to the created button.
 */
inline lv_obj_t *make_back_btn(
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
    back_button_event,
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(target))
  );

  return btn;
}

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