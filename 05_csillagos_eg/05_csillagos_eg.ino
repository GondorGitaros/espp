/*
 * 05 - Csillagos ég / Űrutazás (3D starfield)
 * ESP32-C3 SuperMini + 1.9" ST7789 (320x170)
 *
 * A csillagok középről repülnek feléd, egyre nagyobbak és fényesebbek lesznek.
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
LGFX_Sprite canvas(&tft);

struct Csillag {
  float x; // -160 .. +160
  float y; // -85 .. +85
  float z; // távolság (1 = nagyon közel, 256 = messze)
};

constexpr int CSILLAG_DB = 90;
Csillag csillagok[CSILLAG_DB];

void ujCsillag(Csillag& c) {
  c.x = random(-160, 161);
  c.y = random(-85, 86);
  c.z = random(180, 256);
}

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.setBrightness(220);

  canvas.setColorDepth(16);
  canvas.createSprite(320, 170);

  for (int i = 0; i < CSILLAG_DB; i++) {
    ujCsillag(csillagok[i]);
    csillagok[i].z = random(10, 256); // induláskor legyenek elszórva
  }
}

void loop() {
  canvas.fillScreen(TFT_BLACK);

  for (int i = 0; i < CSILLAG_DB; i++) {
    Csillag& c = csillagok[i];
    c.z -= 4.5f; // közeledik

    if (c.z <= 2.0f) {
      ujCsillag(c);
    }

    // 3D -> 2D vetítés a képernyő közepéhez (160, 85) képest
    int sx = 160 + (int)(c.x * 128.0f / c.z);
    int sy = 85  + (int)(c.y * 128.0f / c.z);

    // Ha kirepült a képernyőről, születik egy új messze
    if (sx < 0 || sx >= 320 || sy < 0 || sy >= 170) {
      ujCsillag(c);
      continue;
    }

    // Minél közelebb van, annál fényesebb és nagyobb
    uint8_t feny = (uint8_t)map((int)c.z, 2, 256, 255, 40);
    uint16_t szin = tft.color565(feny, feny, min(255, feny + 30));

    if (c.z < 90.0f) {
      canvas.fillRect(sx, sy, 3, 3, szin);
    } else if (c.z < 160.0f) {
      canvas.fillRect(sx, sy, 2, 2, szin);
    } else {
      canvas.drawPixel(sx, sy, szin);
    }
  }

  canvas.pushSprite(0, 0);
  delay(16);
}
