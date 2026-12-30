/*
 * 07 - Analóg + digitális óra
 * ESP32-C3 SuperMini + 1.9" ST7789 (320x170)
 *
 * Indulástól számolja az időt (később WiFi / NTP-vel pontos időre is köthető).
 * Bemutatja a körkoordináták (sinf / cosf) használatát óramutatók rajzolásához.
 */

#include <LovyanGFX.hpp>
#include <math.h>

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
LGFX_Sprite canvas(&tft);

// Kiindulási idő (átírhatod bármire, pl. 12:00:00)
constexpr int KEZDO_ORA  = 12;
constexpr int KEZDO_PERC = 0;

void mutatoRajzol(int cx, int cy, float szogFok, int hossz, int vastagsag, uint16_t szin) {
  float rad = (szogFok - 90.0f) * (PI / 180.0f); // -90° = 12 óra felfelé néz
  int vx = cx + (int)(cosf(rad) * hossz);
  int vy = cy + (int)(sinf(rad) * hossz);
  canvas.drawWideLine(cx, cy, vx, vy, vastagsag, szin);
}

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.setBrightness(220);

  canvas.setColorDepth(16);
  canvas.createSprite(320, 170);
}

void loop() {
  uint32_t elteltMp = millis() / 1000;
  uint32_t osszMp   = KEZDO_ORA * 3600UL + KEZDO_PERC * 60UL + elteltMp;

  int ora = (osszMp / 3600) % 24;
  int prc = (osszMp / 60) % 60;
  int mp  = osszMp % 60;

  canvas.fillScreen(tft.color565(10, 14, 24));

  // --- Bal oldal: analóg számlap ---
  const int cx = 85;
  const int cy = 85;
  const int r  = 70;

  canvas.drawCircle(cx, cy, r, TFT_CYAN);
  canvas.drawCircle(cx, cy, r - 1, TFT_CYAN);

  // 12 óra-jelzés
  for (int i = 0; i < 12; i++) {
    float rad = (i * 30.0f - 90.0f) * (PI / 180.0f);
    int x1 = cx + (int)(cosf(rad) * (r - 9));
    int y1 = cy + (int)(sinf(rad) * (r - 9));
    int x2 = cx + (int)(cosf(rad) * (r - 3));
    int y2 = cy + (int)(sinf(rad) * (r - 3));
    canvas.drawLine(x1, y1, x2, y2, TFT_LIGHTGREY);
  }

  // Mutatók (óra, perc, másodperc)
  mutatoRajzol(cx, cy, (ora % 12) * 30.0f + prc * 0.5f, 36, 4, TFT_WHITE);
  mutatoRajzol(cx, cy, prc * 6.0f + mp * 0.1f,          52, 3, TFT_CYAN);
  mutatoRajzol(cx, cy, mp * 6.0f,                       58, 1, TFT_RED);
  canvas.fillCircle(cx, cy, 4, TFT_RED);

  // --- Jobb oldal: digitális kijelzés ---
  char szoveg[16];
  snprintf(szoveg, sizeof(szoveg), "%02d:%02d", ora, prc);

  canvas.setTextColor(TFT_WHITE);
  canvas.setTextSize(4);
  canvas.drawString(szoveg, 180, 52);

  snprintf(szoveg, sizeof(szoveg), ":%02d", mp);
  canvas.setTextColor(TFT_RED);
  canvas.setTextSize(3);
  canvas.drawString(szoveg, 212, 98);

  canvas.pushSprite(0, 0);
  delay(200);
}
