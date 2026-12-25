#pragma once

#include <lvgl.h>

enum class page {
  home,
  erase,
  draw,
  manual,
  settings
};

#include "pages/home.hpp"
#include "pages/erase.hpp"
#include "pages/draw.hpp"
#include "pages/manual.hpp"
#include "pages/settings.hpp"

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