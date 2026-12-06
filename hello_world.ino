/*
  L.U.M FLASHER V1 - Test firmware
  Board: M5StickC Plus2

  Shows "Hello World" on the screen.
  Button A (big front button): changes the colour.
  Button B (side button): shows a counter of presses.

  Library needed: M5Unified (Arduino Library Manager)
  Board package:  M5Stack (Boards Manager) -> board "M5StickCPlus2"
*/

#include <M5Unified.h>

uint16_t colors[] = { TFT_GREEN, TFT_CYAN, TFT_YELLOW, TFT_MAGENTA, TFT_ORANGE, TFT_WHITE };
int colorIndex = 0;
int pressCount = 0;

void drawScreen() {
  M5.Display.fillScreen(TFT_BLACK);

  // Title bar
  M5.Display.fillRect(0, 0, M5.Display.width(), 22, colors[colorIndex]);
  M5.Display.setTextColor(TFT_BLACK, colors[colorIndex]);
  M5.Display.setTextSize(1);
  M5.Display.setTextDatum(middle_center);
  M5.Display.drawString("L.U.M FLASHER V1", M5.Display.width() / 2, 11);

  // Main text
  M5.Display.setTextColor(colors[colorIndex], TFT_BLACK);
  M5.Display.setTextSize(3);
  M5.Display.drawString("Hello", M5.Display.width() / 2, 55);
  M5.Display.drawString("World!", M5.Display.width() / 2, 88);

  // Footer
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(TFT_DARKGREY, TFT_BLACK);
  M5.Display.drawString("A: colour   B: count " + String(pressCount),
                        M5.Display.width() / 2, M5.Display.height() - 10);
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);              // also keeps the Plus2 powered on (power-hold pin)
  M5.Display.setRotation(1);  // landscape, 240 x 135
  M5.Display.setBrightness(120);

  Serial.begin(115200);
  Serial.println("L.U.M FLASHER V1: Hello World!");

  drawScreen();
}

void loop() {
  M5.update();

  if (M5.BtnA.wasPressed()) {
    colorIndex = (colorIndex + 1) % (sizeof(colors) / sizeof(colors[0]));
    drawScreen();
  }

  if (M5.BtnB.wasPressed()) {
    pressCount++;
    drawScreen();
  }

  delay(10);
}
