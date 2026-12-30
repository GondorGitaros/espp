/*
 * 03 - Élő számláló / stopperóra
 * ESP32-C3 SuperMini + 1.9" ST7789 (320x170)
 *
 * Megmutatja, hogyan lehet számokat frissíteni a kijelzőn villogás nélkül:
 * a setTextColor(szövegSzín, háttérSzín) automatikusan felülírja a régi karaktereket.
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
  tft.setRotation(1);
  tft.setBrightness(220);

  // Amit nem kell folyton újrarajzolni, azt elég egyszer megrajzolni itt:
  tft.fillScreen(TFT_BLACK);
  tft.drawRoundRect(8, 8, 304, 154, 12, TFT_DARKGREY);

  tft.setTextColor(TFT_CYAN);
  tft.setTextSize(2);
  tft.drawString("ELTELT IDO", 98, 22);
}

void loop() {
  // millis() = hány ezredmásodperc telt el az ESP32 bekapcsolása óta
  uint32_t ms  = millis();
  int perc     = (ms / 60000) % 60;
  int masodp   = (ms / 1000) % 60;
  int tized    = (ms / 100) % 10;

  // Szöveg összeállítása: pl. "01:23.4"
  char idoSzoveg[16];
  snprintf(idoSzoveg, sizeof(idoSzoveg), "%02d:%02d.%d", perc, masodp, tized);

  // A 2. paraméter (TFT_BLACK) a háttérszín: így felülírja a régi számjegyeket,
  // nem kell az egész képernyőt törölni -> nulla villogás!
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(5);
  tft.drawString(idoSzoveg, 55, 68);

  // Kis haladási csík alul (1 másodpercenként megtelik)
  int csikSzelesseg = (ms % 1000) * 260 / 1000;
  tft.fillRect(30, 134, csikSzelesseg, 10, TFT_GREEN);
  tft.fillRect(30 + csikSzelesseg, 134, 260 - csikSzelesseg, 10, tft.color565(30, 30, 30));

  delay(50);
}
