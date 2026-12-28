// IMPORTANT
// this file is auto generated from
// py generate_pages.py
// do not modify it manually.

#pragma once

enum class page : uint8_t {
  draw,
  erase,
  home,
  manual,
  settings,
  templates
};

#include "pages/draw.hpp"
#include "pages/erase.hpp"
#include "pages/home.hpp"
#include "pages/manual.hpp"
#include "pages/settings.hpp"
#include "pages/templates.hpp"

inline lv_obj_t *create_draw();
inline lv_obj_t *create_erase();
inline lv_obj_t *create_home();
inline lv_obj_t *create_manual();
inline lv_obj_t *create_settings();
inline lv_obj_t *create_templates();

inline lv_obj_t *create_page(page target) {
  lv_obj_t *screen = nullptr;

  switch (target) {
    case page::draw:
      screen = create_draw();
      break;
    case page::erase:
      screen = create_erase();
      break;
    case page::home:
      screen = create_home();
      break;
    case page::manual:
      screen = create_manual();
      break;
    case page::settings:
      screen = create_settings();
      break;
    case page::templates:
      screen = create_templates();
      break;
  }

  return screen;
}
