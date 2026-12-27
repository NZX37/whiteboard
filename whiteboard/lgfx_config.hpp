#pragma once

#include <LovyanGFX.hpp>
#include "pins.hpp"

class LGFX : public lgfx::LGFX_Device {
  lgfx::Bus_SPI _bus;
  lgfx::Panel_ILI9341 _panel;
  lgfx::Touch_XPT2046 _touch;

public:
  LGFX() {
    // SPI bus
    {
      auto cfg = _bus.config();

      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read = 16000000;
      cfg.spi_3wire = false;
      cfg.use_lock = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;

      cfg.pin_sclk = pins::lcd_sck;
      cfg.pin_mosi = pins::lcd_mosi;
      cfg.pin_miso = pins::lcd_miso;
      cfg.pin_dc = pins::lcd_dc;

      _bus.config(cfg);
      _panel.setBus(&_bus);
    }

    // ILI9341 panel
    {
      auto cfg = _panel.config();

      cfg.pin_cs = pins::lcd_cs;
      cfg.pin_rst = pins::lcd_rst;
      cfg.pin_busy = -1;

      cfg.memory_width = 240;
      cfg.memory_height = 320;
      cfg.panel_width = 240;
      cfg.panel_height = 320;

      cfg.offset_x = 0;
      cfg.offset_y = 0;
      cfg.offset_rotation = 0;

      cfg.readable = true;
      cfg.invert = false;
      cfg.rgb_order = false;
      cfg.bus_shared = true;

      _panel.config(cfg);
    }

    // XPT2046 touchscreen
    {
      auto cfg = _touch.config();

      cfg.x_min = 100;
      cfg.x_max = 4000;
      cfg.y_min = 100;
      cfg.y_max = 4000;

      cfg.pin_int = -1;
      cfg.bus_shared = true;
      cfg.offset_rotation = 0;

      cfg.spi_host = SPI2_HOST;
      cfg.freq = 1000000;

      cfg.pin_sclk = pins::lcd_sck;
      cfg.pin_mosi = pins::lcd_mosi;
      cfg.pin_miso = pins::lcd_miso;
      cfg.pin_cs = 32;

      _touch.config(cfg);
      _panel.setTouch(&_touch);
    }

    setPanel(&_panel);
  }
};

inline LGFX lcd;