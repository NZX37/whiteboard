#pragma once

// #include "ui/nav_buttons.hpp"
// #include "ui/confirm_buttons.hpp"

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
  lv_obj_set_style_pad_all(btn, 0, LV_PART_MAIN);

  set_bg_color_to_black(btn);
  lv_obj_set_style_border_color(btn, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(btn, 1, LV_PART_MAIN);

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
  lv_obj_set_style_text_color(label, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_28, LV_PART_MAIN);
  lv_obj_center(label);

  return btn;
}