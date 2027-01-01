#pragma once

#include <lvgl.h>
#include <algorithm>
#include <cstdint>
#include "ui/grid.hpp"
#include "icons.hpp"
#include "geometry/geometry.hpp"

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
  lv_obj_set_style_bg_color(screen, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

  lv_obj_set_style_text_color(screen, lv_color_white(), LV_PART_MAIN);
}

/**
 * @brief Sets an object's background to opaque white and its text to black,
 *        centred.
 *
 * @param obj LVGL object (typically a button) to style.
 * 
 * @code
 * set_bg_color_to_white(btn);
 * @endcode
 */
void set_bg_color_to_white(lv_obj_t *obj) {
  lv_obj_set_style_bg_color(obj, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_MAIN);

  lv_obj_set_style_text_color(obj, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
}

enum class page : uint8_t;

inline lv_obj_t *create_page(page target);

// Navigation history: revisiting a page truncates the chain back to that
// point so back always returns to the origin of the current chain.
inline uint8_t nav_history[32] = {};
inline int nav_history_len = 0;

struct app_state {
  geometry::drawing pending_drawing;
  lv_color_t dne_colour = lv_color_hex(0xE52F32); // 4
  bool is_paused = false; // 1
};

inline app_state state;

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
  lv_obj_set_style_image_recolor(icon, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_image_recolor_opa(icon, LV_OPA_COVER, LV_PART_MAIN);
  return icon;
}

/**
 * @brief Renders a drawing centred and scaled to fit an LVGL canvas.
 *
 * @param parent Canvas container.
 * @param drawing Drawing containing individual pen strokes.
 * @param line_color Colour used for the rendered strokes.
 */
inline void render_drawing(
  lv_obj_t *parent,
  const geometry::drawing &drawing,
  lv_color_t line_color = lv_color_white()
) {
  Serial.println("ENTER render_drawing");
  constexpr float margin = 12.0f;
  constexpr int32_t line_width = 2;

  if (drawing.empty()) return;

  const geometry::bounds bounds =
    geometry::calculate_bounds(drawing);

  Serial.println("Bounds calculated");
  Serial.printf(
    "Bounds valid: %d | %.2f, %.2f to %.2f, %.2f\n",
    bounds.valid,
    bounds.min_x, bounds.min_y,
    bounds.max_x, bounds.max_y
  );

  if (!bounds.valid) return;

  const float canvas_width =
    static_cast<float>(lv_obj_get_width(parent));
  const float canvas_height =
    static_cast<float>(lv_obj_get_height(parent));

  Serial.printf(
    "Canvas dimensions: %.1f x %.1f\n",
    canvas_width,
    canvas_height
  );

  const float drawing_width = bounds.width();
  const float drawing_height = bounds.height();
  const float available_width = canvas_width - 2.0f * margin;
  const float available_height = canvas_height - 2.0f * margin;

  if (available_width <= 0.0f || available_height <= 0.0f) {
    Serial.println("ERROR: Canvas has no available drawing area");
    return;
  }

  float scale = 1.0f;

  if (drawing_width > 0.0f && drawing_height > 0.0f) {
    scale = std::min(
      available_width / drawing_width,
      available_height / drawing_height
    );
  } else if (drawing_width > 0.0f) {
    scale = available_width / drawing_width;
  } else if (drawing_height > 0.0f) {
    scale = available_height / drawing_height;
  }

  const float offset_x =
    (canvas_width - drawing_width * scale) / 2.0f;
  const float offset_y =
    (canvas_height - drawing_height * scale) / 2.0f;

  Serial.printf(
    "Canvas: %.1f x %.1f\n"
    "Scale: %.3f\n"
    "Offset: %.1f, %.1f\n",
    canvas_width,
    canvas_height,
    scale,
    offset_x,
    offset_y
  );

  for (const auto &stroke : drawing) {
    Serial.printf(
      "Stroke has %u points\n",
      static_cast<unsigned>(stroke.size())
    );

    if (stroke.size() < 2) continue;

    auto *points = new lv_point_precise_t[stroke.size()];

    for (size_t i = 0; i < stroke.size(); i++) {
      points[i].x =
        offset_x + (stroke[i].x - bounds.min_x) * scale;
      points[i].y =
        offset_y + (stroke[i].y - bounds.min_y) * scale;
    }

    lv_obj_t *line = lv_line_create(parent);
    Serial.println("LVGL line created");
    Serial.printf(
      "Line object: %d x %d\n",
      static_cast<int>(lv_obj_get_width(line)),
      static_cast<int>(lv_obj_get_height(line))
    );

    lv_obj_set_pos(line, 0, 0);
    lv_obj_set_size(
      line,
      static_cast<int32_t>(canvas_width),
      static_cast<int32_t>(canvas_height)
    );
    lv_obj_set_style_line_color(line, line_color, LV_PART_MAIN);
    lv_obj_set_style_line_width(line, line_width, LV_PART_MAIN);
    lv_obj_set_style_line_rounded(line, true, LV_PART_MAIN);
    lv_line_set_points(
      line,
      points,
      static_cast<uint32_t>(stroke.size())
    );

    Serial.printf(
      "Canvas: %.0f x %.0f | Stroke: %u | First point: %.1f, %.1f\n",
      canvas_width,
      canvas_height,
      static_cast<unsigned>(stroke.size()),
      points[0].x,
      points[0].y
    );

    lv_obj_add_event_cb(
      line,
      [](lv_event_t *event) {
        delete[] static_cast<lv_point_precise_t *>(
          lv_event_get_user_data(event)
        );
      },
      LV_EVENT_DELETE,
      points
    );
  }
}

/**
 * @brief Creates and loads the requested page, then records it as the last page.
 *
 * @param target Page to display.
 *
 * @code
 * show_page(page::settings);
 * @endcode
 */
inline void show_page(page target) {
  // Manage navigation history: revisiting a page truncates the chain
  // back to that point so back always returns to the origin.
  uint8_t target_u8 = static_cast<uint8_t>(target);
  int found = -1;
  for (int i = 0; i < nav_history_len; i++) {
    if (nav_history[i] == target_u8) {
      found = i;
      break;
    }
  }
  if (found >= 0) {
    nav_history_len = found + 1;
  } else if (nav_history_len < 32) {
    nav_history[nav_history_len++] = target_u8;
  }

  lv_obj_t *screen = create_page(target);

  lv_obj_t *old_screen = lv_screen_active();

  if (screen != nullptr) {
    lv_screen_load(screen);

    if (old_screen != nullptr && old_screen != screen) {
      lv_obj_delete(old_screen);
    }
  }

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

  lv_obj_set_style_bg_color(overlay, lv_color_black(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(overlay, LV_OPA_60, LV_PART_MAIN);
  lv_obj_set_style_border_width(overlay, 0, LV_PART_MAIN);
  lv_obj_set_style_radius(overlay, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_all(overlay, 0, LV_PART_MAIN);

  lv_obj_t *dialog = lv_obj_create(overlay);

  lv_obj_set_size(dialog, w, h);
  lv_obj_align(dialog, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_bg_color(dialog, lv_color_hex(0x202020), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(dialog, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_border_color(dialog, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_border_width(dialog, 2, LV_PART_MAIN);

  return dialog;
}

#include "ui/control_buttons.hpp"
#include "ui/nav_buttons.hpp"
#include "ui/confirm_buttons.hpp"

#include "generated_pages.hpp"
