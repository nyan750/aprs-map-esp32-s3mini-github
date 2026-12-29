#pragma once
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#ifdef CYD35
// CYD 3.5" (ESP32-3248S035, classic ESP32-WROOM-32E) + ST7796
// 320x480 touch module. Display config is the user's proven
// Nightscout CYD35 setup: VSPI SCK=GPIO14 MOSI=GPIO13 MISO=GPIO12
// DC=GPIO2 CS=GPIO15, RST tied to the board reset (-1), backlight
// GPIO27 (Light_PWM). Touch XPT2046 (R variant) SHARES the display
// SPI bus: CLK=GPIO14 DIN=GPIO13 DO=GPIO12 CS=GPIO33 IRQ=GPIO36.
// (v1/v2 used CLK25/DIN32/DO39 - those are the 2.8" 2432S028 touch
// pins; on the 3248S035 they connect to nothing, which is why v2's
// touch was completely dead. The 3248S035C capacitive variant instead
// has a GT911 on I2C - if v3 still sees no touch, that is the next
// suspect.)
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7796    _panel;
  lgfx::Bus_SPI         _bus;
  lgfx::Light_PWM       _light;
#ifndef CYD_NOTOUCH
  lgfx::Touch_XPT2046   _touch;
#endif
public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host    = VSPI_HOST;
      cfg.spi_mode    = 0;
      cfg.freq_write  = 40000000;
      cfg.freq_read   = 16000000;
      cfg.spi_3wire   = false;
      cfg.use_lock    = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk = 14;
      cfg.pin_mosi = 13;
      cfg.pin_miso = 12;
      cfg.pin_dc   = 2;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs   = 15;
      cfg.pin_rst  = -1;
      cfg.pin_busy = -1;
      cfg.panel_width   = 320;
      cfg.panel_height  = 480;
      cfg.memory_width  = 320;
      cfg.memory_height = 480;
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      cfg.offset_rotation = 0;
      cfg.dummy_read_pixel = 8;
      cfg.dummy_read_bits  = 1;
      cfg.readable  = true;
      cfg.invert    = false;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false;
      cfg.bus_shared = true;   // touch shares the VSPI host
      _panel.config(cfg);
    }
    {
      auto cfg = _light.config();
      cfg.pin_bl = 27;
      cfg.invert = false;
      cfg.freq   = 44100;
      cfg.pwm_channel = 7;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
#ifndef CYD_NOTOUCH
    {
      auto cfg = _touch.config();
      cfg.freq     = 1000000;
      cfg.x_min    = 300;
      cfg.x_max    = 3900;
      cfg.y_min    = 400;
      cfg.y_max    = 3900;
      cfg.pin_int  = 36;
      cfg.bus_shared = true;   // CYD v3: touch shares the display VSPI
      cfg.offset_rotation = 0;  // bus (XPT2046 CS33/IRQ36 only) - v2's
      cfg.spi_host = VSPI_HOST; // separate HSPI on pins 25/32/39 talked
      cfg.pin_sclk = 14;        // to nothing: those are 2432S028 pins,
      cfg.pin_mosi = 13;        // not 3248S035 pins.
      cfg.pin_miso = 12;
      cfg.pin_cs   = 33;
      _touch.config(cfg);
      _panel.setTouch(&_touch);
    }
#endif
    setPanel(&_panel);
  }
};
#else

// ESP32-S3 Super Mini (REPLACEMENT unit, 2026-11-19) + 2.8" TFT SPI 240x320 V1.1
//   Classic red module, ILI9341-class panel + XPT2046 resistive touch (U1 fitted).
//   Original wiring RESTORED at the user's request (the GPIO12-dead finding
//   applied to the OLD ESP32 unit only):
//   Display bus : SPI SCLK=GPIO12 MOSI=GPIO11 MISO=GPIO13 DC=GPIO9
//   Panel       : CS=GPIO10 RST=GPIO8, LED -> GPIO13 (PWM, unified with blue)
//   Touch bus   : separate SPI, T_CLK=GPIO6 T_DIN=GPIO5 T_DO=GPIO4
//                 T_CS=GPIO2 T_IRQ=GPIO1
//   SD          : module SD slot NOT used (SD_CS stays unconnected)
//   Buttons     : none (touch replaces them)
class LGFX : public lgfx::LGFX_Device {
#ifdef LCD35S
  lgfx::Panel_ST7796    _panel;   // S3 v40s: blue 3.5" 480x320 ST7796 module (3.3V)
#elif defined(LCD35)
  lgfx::Panel_ILI9488   _panel;   // S3 v30: 3.5" 480x320 module
#else
  lgfx::Panel_ILI9341   _panel;
#endif
  lgfx::Bus_SPI         _bus;
  lgfx::Light_PWM       _light;   // LED/BL on GPIO13 (PWM) - all S3 modules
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
      cfg.pin_sclk = 9;    // D10
      cfg.pin_mosi = 8;    // D9
      cfg.pin_miso = -1;   // front-header-only wiring
      cfg.pin_dc   = 7;    // D8
#else
      cfg.pin_sclk = 12;
      cfg.pin_mosi = 11;
      cfg.pin_miso = -1;   // S3: panel reads are never used (ID readback
                           // is all-00); GPIO13 is the LED/BL PWM instead
      cfg.pin_dc   = 9;
#endif
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
#ifdef XIAO_PLUS_FRONT_PINS
      cfg.pin_cs   = 43;   // D6
      cfg.pin_rst  = 44;   // D7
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
#ifdef PANEL_INVERT
      cfg.invert    = true;    // variant 2.8" module with inverted polarity (shows white bg / black text on the standard build)
#else
      cfg.invert    = false;   // HYPOTHESIS: typical ILI9341 module, inversion OFF
#endif
      cfg.rgb_order = false;   // HYPOTHESIS: RGB order
      cfg.dlen_16bit = false;
      cfg.bus_shared = false;
      _panel.config(cfg);
    }
    {
      auto cfg = _light.config();
      cfg.pin_bl = 13;   // LED/BL: 3.3V direct -> GPIO13 PWM (all S3 modules)
      cfg.invert = false;
      cfg.freq   = 44100;
      cfg.pwm_channel = 7;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
#ifndef BUTTON_UI
    {
      auto cfg = _touch.config();
      cfg.freq     = 1000000;
      cfg.x_min    = 300;
      cfg.x_max    = 3900;
      cfg.y_min    = 400;
      cfg.y_max    = 3900;
#ifdef TOUCH_NO_IRQ
      // Red 4.0" module (2026-12-22): PENIRQ/T_IRQ never goes LOW
      // although raw ADC values are normal, so LGFX must not gate
      // touch reads on GPIO1. Polling relies on the raw/z filters
      // in LGFX plus the railed-value rejection in main.cpp;
      // untouched raw x read 4026 (railed) on this module.
      cfg.pin_int  = -1;
#else
      cfg.pin_int  = 1;
#endif
      cfg.bus_shared = false;
      cfg.offset_rotation = 0;
      cfg.spi_host = SPI3_HOST;
      cfg.pin_sclk = 6;   // XIAO: D5
      cfg.pin_mosi = 5;   // XIAO: D4
      cfg.pin_miso = 4;   // XIAO: D3
      cfg.pin_cs   = 2;   // XIAO: D1, T_IRQ=GPIO1=D0
      _touch.config(cfg);
      _panel.setTouch(&_touch);
    }
#endif
    setPanel(&_panel);
  }
};
#endif  // CYD35
