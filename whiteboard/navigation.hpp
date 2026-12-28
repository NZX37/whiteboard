#pragma once

#include <lvgl.h>
#include <algorithm>
#include <cstdint>

enum class page : uint8_t {
  home,
  erase,
  draw,
  manual,
  settings
};

struct app_state {
  lv_color_t dne_colour = lv_color_hex(0xE52F32); // 4
  page last_page = page::home; // 1
  bool is_paused = false; // 1
};

inline app_state state;

/**
 * @brief Sets a screen's background to opaque black and its text to white.
 *
 * @param screen LVGL screen or object to style.
 *
 * @code
 * set_bg_color_to_black(screen);
 * @endcode
 */
void set_bg_color_to_black(lv_obj_t *screen) {
  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);

  lv_obj_set_style_text_color(screen, lv_color_white(), 0);
}

/**
 * Creates a scaled LVGL image inside a parent object.

 * @code
 * lv_obj_t *icon = make_icon(button, &icon_image, 32);
 * @endcode
 *
 * @param target Parent LVGL object.
 * @param pic    LVGL image descriptor.
 * @param size   Desired icon size in pixels.
 *
 * @return Pointer to the created image object.
 */
lv_obj_t *make_icon(lv_obj_t *target, const lv_image_dsc_t *pic, int size) {
  lv_obj_t *icon = lv_image_create(target);
  lv_image_set_src(icon, pic);
  lv_image_set_scale(icon, size * 256 / pic->header.w);
  lv_obj_set_size(icon, size, size);
  lv_obj_set_style_image_recolor(icon, lv_color_white(), 0);
  lv_obj_set_style_image_recolor_opa(icon, LV_OPA_COVER, 0);
  return icon;
}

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

inline lv_obj_t *create_home();
inline lv_obj_t *create_erase();
inline lv_obj_t *create_draw();
inline lv_obj_t *create_manual();
inline lv_obj_t *create_settings();

/**
 * @brief Creates and loads the requested page, then records it as the last page.
 *
 * @param target Page to display.
 *
 * @code
 * show_page(page::settings);
 * @endcode
 */
void show_page(page target) {
  lv_obj_t *screen = nullptr;

  switch (target) {
    case page::home:
      screen = create_home();
      break;

    case page::erase:
      screen = create_erase();
      break;

    case page::draw:
      screen = create_draw();
      break;

    case page::manual:
      screen = create_manual();
      break;

    case page::settings:
      screen = create_settings();
      break;
  }

  if (screen) {
    lv_screen_load(screen);
  }

  state.last_page = target;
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

struct grid_data {
  int32_t *cols;
  int32_t *rows;
};

/**
 * Frees the grid descriptor arrays when their screen is deleted.

 * This is registered automatically by make_grid().
 * @code
 * make_grid(screen, 2, 2);
 * // The arrays are freed when screen is deleted.
 * @endcode
 *
 * @param e LVGL deletion event.
 */
inline void delete_grid(lv_event_t *e) {
  auto *data = static_cast<grid_data *>(lv_event_get_user_data(e));

  delete[] data->cols;
  delete[] data->rows;
  delete data;
}

/**
 * Creates a grid with dynamically sized rows and columns.

 * @code
 * make_grid(screen, 3, 2); // 3 columns and 2 rows
 * @endcode
 *
 * @param screen  LVGL object to apply the grid layout to.
 * @param col_num Number of columns.
 * @param row_num Number of rows.
 */
inline void make_grid(lv_obj_t *screen, int col_num, int row_num) {
  auto *data = new grid_data;

  data->cols = new int32_t[col_num + 1];
  data->rows = new int32_t[row_num + 1];

  for (int i = 0; i < col_num; i++) {
    data->cols[i] = LV_GRID_FR(1);
  }
  data->cols[col_num] = LV_GRID_TEMPLATE_LAST;

  for (int i = 0; i < row_num; i++) {
    data->rows[i] = LV_GRID_FR(1);
  }
  data->rows[row_num] = LV_GRID_TEMPLATE_LAST;

  lv_obj_set_layout(screen, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(screen, data->cols, data->rows);

  lv_obj_add_event_cb(
    screen,
    delete_grid,
    LV_EVENT_DELETE,
    data
  );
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
 * Creates a centred modal dialog with a dimmed background overlay.

 * @code
 * lv_obj_t *dialog = make_modal(screen, 240, 140);
 * lv_obj_t *message = lv_label_create(dialog);
 * lv_label_set_text(message, "Are you sure?");
 * lv_obj_center(message);
 * @endcode
 *
 * @param parent Parent object, usually the active screen.
 * @param w      Width of the dialog.
 * @param h      Height of the dialog.
 * @return       Pointer to the dialog object.
 */
inline lv_obj_t *make_modal(lv_obj_t *parent, int w, int h) {
  lv_obj_t *overlay = lv_obj_create(parent);

  lv_obj_set_size(overlay, LV_PCT(100), LV_PCT(100));
  lv_obj_center(overlay);

  lv_obj_set_style_bg_color(overlay, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(overlay, LV_OPA_60, 0);
  lv_obj_set_style_border_width(overlay, 0, 0);
  lv_obj_set_style_radius(overlay, 0, 0);

  lv_obj_t *dialog = lv_obj_create(overlay);

  lv_obj_set_size(dialog, w, h);
  lv_obj_center(dialog);

  lv_obj_set_style_bg_color(dialog, lv_color_hex(0x202020), 0);
  lv_obj_set_style_bg_opa(dialog, LV_OPA_COVER, 0);
  lv_obj_set_style_border_color(dialog, lv_color_white(), 0);
  lv_obj_set_style_border_width(dialog, 2, 0);

  return dialog;
}

/**
 * Navigates to the destination page stored in the button's user data.
 *
 * @param e LVGL click event.
 */
inline void back_button_event_with_popup(lv_event_t *e) {

  
  page target = static_cast<page>(
    reinterpret_cast<uintptr_t>(lv_event_get_user_data(e))
  );

  show_page(target);
}

/**
 * Creates a navigation button containing text, showing a popup before continuing.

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
lv_obj_t *make_back_btn_with_popup() {
  lv_obj_t *btn = make_control_btn(parent, w, h, text);

  lv_obj_set_style_text_font(
    lv_obj_get_child(btn, 0),
    &lv_font_montserrat_16,
    0
  );

  lv_obj_add_event_cb(
    btn,
    back_button_event_with_popup,
    LV_EVENT_CLICKED,
    reinterpret_cast<void *>(static_cast<uintptr_t>(target))
  );

  return btn;
}

#include "icons.hpp"
#include "pages/home.hpp"
#include "pages/erase.hpp"
#include "pages/draw.hpp"
#include "pages/manual.hpp"
#include "pages/settings.hpp"