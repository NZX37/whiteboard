#pragma once

// #include "ui/control_buttons.hpp"
// #include "ui/confirm_buttons.hpp"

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
inline lv_obj_t *make_btn(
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
  lv_obj_set_style_radius(btn, 0, LV_PART_MAIN);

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
  lv_obj_set_style_text_font(label, font, LV_PART_MAIN);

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
 * lv_obj_add_event_cb(
 *   confirm_btn,
 *   back_button_event,
 *   LV_EVENT_CLICKED,
 *   reinterpret_cast<void *>(static_cast<uintptr_t>(page::home))
 * );
 * @endcode
 *
 * @param e LVGL click event.
 */
inline void back_button_event(lv_event_t *e) {
  page target = static_cast<page>(
    reinterpret_cast<uintptr_t>(lv_event_get_user_data(e))
  );

  // Serial.printf("Target page: %u\n", static_cast<unsigned>(target));

  show_page(target);
}

/**
 * Pops the current page off the navigation history and returns to the
 * previous page in the chain.
 *
 * Used by make_back_btn() so that back always returns to the page where the
 * current navigation chain started, rather than the immediately preceding
 * page when a page has been revisited.
 *
 * @param e LVGL click event (unused).
 */
inline void nav_back_event(lv_event_t *e) {
  (void)e;
  if (nav_history_len > 0) {
    nav_history_len--;
  }
  if (nav_history_len > 0) {
    show_page(static_cast<page>(nav_history[nav_history_len - 1]));
  }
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
  (void)target;
  lv_obj_t *btn = make_control_btn(parent, w, h, icon);

  lv_obj_add_event_cb(
    btn,
    nav_back_event,
    LV_EVENT_CLICKED,
    nullptr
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
  (void)target;
  lv_obj_t *btn = make_control_btn(parent, w, h, text);

  lv_obj_set_style_text_font(
    lv_obj_get_child(btn, 0),
    &lv_font_montserrat_16,
    LV_PART_MAIN
  );

  lv_obj_add_event_cb(
    btn,
    nav_back_event,
    LV_EVENT_CLICKED,
    nullptr
  );

  return btn;
}
