/*
 * 04 - Pattogó labda (villogásmentes animáció canvas-szal)
 * ESP32-C3 SuperMini + 1.9" ST7789 (320x170)
 *
 * Ha animációt csinálsz, egy memóriabeli vászonra (LGFX_Sprite canvas) rajzolj,
 * majd a képkocka végén egy lépésben küldd ki: canvas.pushSprite(0, 0).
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

Display     tft;
LGFX_Sprite canvas(&tft); // teljes képernyős puffer a memóriában (320x170)

// A labda adatai
int x = 160, y = 85;
int vx = 3,  vy = 2;
const int sugar = 14;

uint16_t szinek[] = { TFT_RED, TFT_GREEN, TFT_CYAN, TFT_YELLOW, TFT_MAGENTA };
int szinIndex = 0;
int pattanasok = 0;

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.setBrightness(220);

  canvas.setColorDepth(16);
  canvas.createSprite(320, 170);
}

void loop() {
  // 1. Pozíció frissítése
  x += vx;
  y += vy;

  bool koppant = false;
  if (x <= sugar + 2 || x >= 318 - sugar) {
    vx = -vx;
    koppant = true;
  }
  if (y <= sugar + 2 || y >= 168 - sugar) {
    vy = -vy;
    koppant = true;
  }

  // Falnak ütközéskor színváltás
  if (koppant) {
    szinIndex = (szinIndex + 1) % 5;
    pattanasok++;
  }

  // 2. Rajzolás a memóriabeli vászonra (még nem látszik a kijelzőn)
  canvas.fillScreen(TFT_BLACK);
  canvas.drawRect(0, 0, 320, 170, TFT_DARKGREY);

  canvas.setTextColor(TFT_LIGHTGREY);
  canvas.setTextSize(1);
  canvas.setCursor(10, 8);
  canvas.printf("Pattanasok: %d", pattanasok);

  // Labda + kis fehér csillanás rajta
  canvas.fillCircle(x, y, sugar, szinek[szinIndex]);
  canvas.fillCircle(x - 4, y - 4, 4, TFT_WHITE);

  // 3. Kész képkocka kiküldése egy lépésben -> nulla villogás!
  canvas.pushSprite(0, 0);

  delay(16); // ~60 FPS
}
