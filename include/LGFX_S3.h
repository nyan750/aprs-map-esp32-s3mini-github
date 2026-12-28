#pragma once
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// ESP32-S3 Super Mini + 2.8" TFT SPI 240x320 V1.1 module
//   Classic red module, ILI9341-class panel + XPT2046 resistive touch.
//   Display bus : SPI SCLK=GPIO12 MOSI=GPIO11 MISO=GPIO13 DC=GPIO9
//   Panel       : CS=GPIO10 RST=GPIO8, LED -> 3.3V (Q1 transistor on module)
//                 VCC = 5V (module regulator fitted, jumper J1 open)
//   Touch bus   : separate SPI, T_CLK=GPIO6 T_DIN=GPIO5 T_DO=GPIO4
//                 T_CS=GPIO2 T_IRQ=GPIO1
//   SD          : module SD slot NOT used (SD_CS stays unconnected)
//   Buttons     : none in the touch build; the button build
//                 (env esp32-s3-supermini-btn, -DBUTTON_UI=1) uses
//                 4 buttons to GND: A=GPIO4 B=GPIO5 C=GPIO6 D=GPIO7
//                 (the touch bus pins are free on a non-touch LCD)
//   3.5" module : red "3.5\" TFT SPI 480X320 V1.0" module (ILI9488,
//                 no touch) uses env esp32-s3-supermini-35 (-DLCD35=1);
//                 same display wiring, 480x320, buttons as above.
//   Note: the 2.8" panel returns byte-swapped RGB565 from pushImage;
//   the firmware's colour map data is stored byte-swapped to match
//   (see src/main.cpp panelPack565 / colorAt). The 3.5" panel does
//   NOT byte-swap, and its 565 push path renders pale mid-tones
//   pink - the LCD35 build converts map pixels to RGB888 at push
//   time instead (see src/main.cpp pushMap565). The blue 3.5"
//   ST7796 module uses env esp32-s3-supermini-35s (-DLCD35S=1);
//   same 480x320 geometry and wiring, Panel_ST7796, also RGB888.
class LGFX : public lgfx::LGFX_Device {
#ifdef LCD35S
  lgfx::Panel_ST7796    _panel;   // S3 v42s: blue 3.5" 480x320 ST7796 module (3.3V)
#elif defined(LCD35)
  lgfx::Panel_ILI9488   _panel;   // S3 v30: 3.5" 480x320 module
#else
  lgfx::Panel_ILI9341   _panel;
#endif
  lgfx::Bus_SPI         _bus;
#ifndef BUTTON_UI
  lgfx::Touch_XPT2046   _touch;
#endif

public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host    = SPI2_HOST;
      cfg.spi_mode    = 0;
#if defined(LCD35) || defined(LCD35S)
      cfg.freq_write  = 40000000;   // S3 v36: was 20 MHz - the 480x320
                                    // frame in 888 is 3x the bytes of the
                                    // 2.8" build, so 20 MHz made zoom
                                    // redraws visibly slow (user report)
      cfg.freq_read   = 6000000;
#else
      cfg.freq_write  = 40000000;
      cfg.freq_read   = 16000000;
#endif
      cfg.spi_3wire   = false;
      cfg.use_lock    = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
#ifdef XIAO_PLUS_FRONT_PINS
      cfg.pin_sclk = 9;   // D10
      cfg.pin_mosi = 8;   // D9
      cfg.pin_miso = -1;  // front-header-only wiring
      cfg.pin_dc   = 7;   // D8
#else
      cfg.pin_sclk = 12;
      cfg.pin_mosi = 11;
      cfg.pin_miso = 13;
      cfg.pin_dc   = 9;
#endif
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
#ifdef XIAO_PLUS_FRONT_PINS
      cfg.pin_cs   = 43;  // D6
      cfg.pin_rst  = 44;  // D7
#else
      cfg.pin_cs   = 10;
      cfg.pin_rst  = 8;
#endif
      cfg.pin_busy = -1;
#if defined(LCD35) || defined(LCD35S)
      cfg.panel_width   = 320;
      cfg.panel_height  = 480;
      cfg.memory_width  = 320;
      cfg.memory_height = 480;
#else
      cfg.panel_width   = 240;
      cfg.panel_height  = 320;
      cfg.memory_width  = 240;
      cfg.memory_height = 320;
#endif
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      cfg.offset_rotation = 0;
      cfg.readable  = true;
      cfg.invert    = false;   // HYPOTHESIS: typical ILI9341 module, inversion OFF
      cfg.rgb_order = false;   // HYPOTHESIS: RGB order
      cfg.dlen_16bit = false;
      cfg.bus_shared = false;
      _panel.config(cfg);
    }
#ifndef BUTTON_UI
    {
      auto cfg = _touch.config();
      cfg.freq     = 1000000;
      cfg.x_min    = 300;
      cfg.x_max    = 3900;
      cfg.y_min    = 400;
      cfg.y_max    = 3900;
      cfg.pin_int  = 1;
      cfg.bus_shared = false;
      cfg.offset_rotation = 0;
#ifdef XIAO_PLUS_FRONT_PINS
      cfg.spi_host = SPI3_HOST;
      cfg.pin_sclk = 6;   // D5
      cfg.pin_mosi = 5;   // D4
      cfg.pin_miso = 4;   // D3
      cfg.pin_cs   = 2;   // D1
      cfg.pin_int  = 1;   // D0
#else
      cfg.spi_host = SPI3_HOST;
      cfg.pin_sclk = 6;
      cfg.pin_mosi = 5;
      cfg.pin_miso = 4;
      cfg.pin_cs   = 2;
#endif
      _touch.config(cfg);
      _panel.setTouch(&_touch);
    }
#endif
    setPanel(&_panel);
  }
};
