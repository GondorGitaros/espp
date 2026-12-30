/*
 * 06 - Szivárvány hullám + fényerő szabályzás
 * ESP32-C3 SuperMini + 1.9" ST7789 (320x170)
 *
 * Színes szinuszhullámokat rajzol és bemutatja a PWM háttérvilágítás kezelését.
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

// Szivárvány szín számítása 0..255 szögből (HSV-szerű egyszerű képlet)
uint16_t szivarvany(uint8_t pos) {
  if (pos < 85) {
    return tft.color565(255 - pos * 3, pos * 3, 0);
  } else if (pos < 170) {
    pos -= 85;
    return tft.color565(0, 255 - pos * 3, pos * 3);
  } else {
    pos -= 170;
    return tft.color565(pos * 3, 0, 255 - pos * 3);
  }
}

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.setBrightness(220);

  canvas.setColorDepth(16);
  canvas.createSprite(320, 170);
}

void loop() {
  float t = millis() * 0.003f; // idő (ez hajtja a hullámot)

  canvas.fillScreen(TFT_BLACK);

  // 3 egymást követő szivárvány hullám
  for (int x = 0; x < 320; x += 2) {
    uint8_t szinKod = (uint8_t)((x + (int)(t * 40)) % 256);
    uint16_t szin = szivarvany(szinKod);

    int y1 = 85 + (int)(sinf(x * 0.03f + t) * 45.0f);
    int y2 = 85 + (int)(sinf(x * 0.03f + t + 1.2f) * 32.0f);
    int y3 = 85 + (int)(sinf(x * 0.03f + t + 2.4f) * 20.0f);

    canvas.fillCircle(x, y1, 3, szin);
    canvas.fillCircle(x, y2, 2, szivarvany((uint8_t)(szinKod + 60)));
    canvas.drawPixel(x, y3, TFT_WHITE);
  }

  canvas.setTextColor(TFT_WHITE);
  canvas.setTextSize(2);
  canvas.drawString("ESP32-C3 + ST7789", 56, 8);

  // Finoman pulzáló háttérvilágítás (120..255 között)
  uint8_t fenyero = (uint8_t)(185 + 65 * sinf(t * 0.6f));
  tft.setBrightness(fenyero);

  canvas.pushSprite(0, 0);
  delay(16);
}
