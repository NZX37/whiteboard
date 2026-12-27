#pragma once

#include <lvgl.h>

enum class page {
  home,
  erase,
  draw,
  manual,
  settings
};

/// sets the bg color of the screen to black
void set_bg_color_to_black(lv_obj_t *screen) {
  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);

  lv_obj_set_style_text_color(screen, lv_color_white(), 0);
}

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

  lv_obj_t *img = make_icon(btn, icon, 40);
  lv_obj_center(img);

  return btn;
}

/**
 * Creates a styled control button containing a centred LVGL symbol.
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
}

/**
 * makes a button for those 2x2 grid things.
 * Creates a grid-aligned navigation button containing an icon and label.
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

#include "icons.hpp"
#include "pages/home.hpp"
#include "pages/erase.hpp"
#include "pages/draw.hpp"
#include "pages/manual.hpp"
#include "pages/settings.hpp"