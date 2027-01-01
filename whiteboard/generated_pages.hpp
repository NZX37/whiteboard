// IMPORTANT
// this file is auto generated from
// py generate_pages.py
// do not modify it manually.

#pragma once

enum class page : uint8_t {
  cal,
  draw,
  drawing,
  erase,
  home,
  hw,
  manual,
  parallelo,
  scale,
  settings,
  shapes,
  templates,
  text,
  triangle
};

#include "pages/cal.hpp"
#include "pages/draw.hpp"
#include "pages/drawing.hpp"
#include "pages/erase.hpp"
#include "pages/home.hpp"
#include "pages/hw.hpp"
#include "pages/manual.hpp"
#include "pages/parallelo.hpp"
#include "pages/scale.hpp"
#include "pages/settings.hpp"
#include "pages/shapes.hpp"
#include "pages/templates.hpp"
#include "pages/text.hpp"
#include "pages/triangle.hpp"

inline lv_obj_t *create_cal();
inline lv_obj_t *create_draw();
inline lv_obj_t *create_drawing();
inline lv_obj_t *create_erase();
inline lv_obj_t *create_home();
inline lv_obj_t *create_hw();
inline lv_obj_t *create_manual();
inline lv_obj_t *create_parallelo();
inline lv_obj_t *create_scale();
inline lv_obj_t *create_settings();
inline lv_obj_t *create_shapes();
inline lv_obj_t *create_templates();
inline lv_obj_t *create_text();
inline lv_obj_t *create_triangle();

inline lv_obj_t *create_page(page target) {
  lv_obj_t *screen = nullptr;

  switch (target) {
    case page::cal:
      screen = create_cal();
      break;
    case page::draw:
      screen = create_draw();
      break;
    case page::drawing:
      screen = create_drawing();
      break;
    case page::erase:
      screen = create_erase();
      break;
    case page::home:
      screen = create_home();
      break;
    case page::hw:
      screen = create_hw();
      break;
    case page::manual:
      screen = create_manual();
      break;
    case page::parallelo:
      screen = create_parallelo();
      break;
    case page::scale:
      screen = create_scale();
      break;
    case page::settings:
      screen = create_settings();
      break;
    case page::shapes:
      screen = create_shapes();
      break;
    case page::templates:
      screen = create_templates();
      break;
    case page::text:
      screen = create_text();
      break;
    case page::triangle:
      screen = create_triangle();
      break;
  }

  return screen;
}
