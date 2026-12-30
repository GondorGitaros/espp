/*
 * 02 - Alakzatok és színek
 * ESP32-C3 SuperMini + 1.9" ST7789 (320x170)
 *
 * Bemutatja az alap rajzoló függvényeket (téglalap, kör, háromszög, vonal)
 * és a saját RGB színek keverését (tft.color565).
 */

#include <LovyanGFX.hpp>

class Display : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 panel;
  lgfx::Bus_SPI      bus;
  lgfx::Light_PWM    bl;

public:
  Display() {
    auto b = bus.config();
    b.spi_host   = SPI2_HOST;
    b.spi_mode   = 0;
    b.freq_write = 40000000;
    b.pin_sclk   = 6;
    b.pin_mosi   = 7;
    b.pin_miso   = -1;
    b.pin_dc     = 3;
    bus.config(b);
    panel.setBus(&bus);

    auto p = panel.config();
    p.pin_cs       = 10;
    p.pin_rst      = 1;
    p.panel_width  = 170;
    p.panel_height = 320;
    p.offset_x     = 35;
    p.invert       = true;
    panel.config(p);

    auto l = bl.config();
    l.pin_bl      = 0;
    l.pwm_channel = 0;
    bl.config(l);
    panel.setLight(&bl);

    setPanel(&panel);
  }
};

Display tft;

void setup() {
  tft.init();
  tft.setRotation(1);      // 320 x 170
  tft.setBrightness(220);

  // Sötétkék háttér saját RGB színből: color565(Piros, Zöld, Kék) 0..255 között
  uint16_t hatter = tft.color565(12, 18, 36);
  uint16_t narancs = tft.color565(255, 140, 0);
  uint16_t lila    = tft.color565(170, 80, 255);

  tft.fillScreen(hatter);

  // Keret a képernyő szélére
  tft.drawRect(2, 2, 316, 166, TFT_CYAN);

  // Cím felül
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.drawString("Alakzatok & Szinek", 50, 12);

  // Elválasztó vonal
  tft.drawLine(20, 38, 300, 38, TFT_DARKGREY);

  // 1. Lekerekített téglalap (x, y, szélesség, magasság, sarok-sugár, szín)
  tft.fillRoundRect(20, 55, 75, 55, 10, TFT_GREEN);
  tft.drawRoundRect(20, 55, 75, 55, 10, TFT_WHITE);

  // 2. Kör + üres körvonal
  tft.fillCircle(145, 82, 28, narancs);
  tft.drawCircle(145, 82, 34, TFT_YELLOW);

  // 3. Háromszög (3 sarokpont x,y koordinátái)
  tft.fillTriangle(210, 110, 250, 52, 290, 110, lila);

  // Színátmenetes csík alul (1 pixel széles vonalakból)
  for (int x = 20; x < 300; x++) {
    uint8_t r = map(x, 20, 299, 0, 255);
    uint8_t b = 255 - r;
    tft.drawFastVLine(x, 132, 22, tft.color565(r, 60, b));
  }
}

void loop() {
}
