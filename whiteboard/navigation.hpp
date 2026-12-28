#pragma once

#include <lvgl.h>
#include <algorithm>
#include <cstdint>

enum class page : uint8_t {
  home,
  erase,
  draw,
  manual,
  settings,
  templates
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

  lv_obj_add_flag(overlay, LV_OBJ_FLAG_IGNORE_LAYOUT);

  lv_obj_set_size(overlay, LV_PCT(100), LV_PCT(100));
  lv_obj_center(overlay);

  lv_obj_set_style_bg_color(overlay, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(overlay, LV_OPA_60, 0);
  lv_obj_set_style_border_width(overlay, 0, 0);
  lv_obj_set_style_radius(overlay, 0, 0);
  lv_obj_set_style_pad_all(overlay, 0, 0);

  lv_obj_t *dialog = lv_obj_create(overlay);

  lv_obj_set_size(dialog, w, h);
  lv_obj_align(dialog, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_bg_color(dialog, lv_color_hex(0x202020), 0);
  lv_obj_set_style_bg_opa(dialog, LV_OPA_COVER, 0);
  lv_obj_set_style_border_color(dialog, lv_color_white(), 0);
  lv_obj_set_style_border_width(dialog, 2, 0);

  return dialog;
}

#include "icons.hpp"
#include "ui/control_buttons.hpp"
#include "ui/nav_buttons.hpp"
#include "ui/confirm_buttons.hpp"
#include "pages/home.hpp"
#include "pages/erase.hpp"
#include "pages/draw.hpp"
#include "pages/manual.hpp"
#include "pages/settings.hpp"
// #include "pages/templates.hpp"