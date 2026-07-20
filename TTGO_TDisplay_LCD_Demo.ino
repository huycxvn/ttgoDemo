#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();

const int BUTTON_LEFT = 35;
const int BUTTON_RIGHT = 0;
const int TFT_BACKLIGHT = 4;

const unsigned long UPDATE_INTERVAL_MS = 250;

uint16_t backgroundColors[] = {
  TFT_NAVY,
  TFT_DARKGREEN,
  TFT_MAROON,
  TFT_BLACK
};

int colorIndex = 0;
unsigned long lastUpdateMs = 0;
unsigned long startMs = 0;

void drawFrame() {
  tft.fillScreen(backgroundColors[colorIndex]);
  tft.drawRoundRect(4, 4, 232, 127, 8, TFT_WHITE);

  tft.setTextDatum(TC_DATUM);
  tft.setTextColor(TFT_YELLOW, backgroundColors[colorIndex]);
  tft.drawString("TTGO LCD DEMO", 120, 14, 4);

  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_WHITE, backgroundColors[colorIndex]);
  tft.drawString("Left: doi mau", 18, 92, 2);
  tft.drawString("Right: reset", 132, 92, 2);
}

void drawStatus() {
  unsigned long seconds = (millis() - startMs) / 1000;

  tft.fillRect(18, 45, 204, 36, backgroundColors[colorIndex]);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_CYAN, backgroundColors[colorIndex]);
  tft.drawString(String(seconds) + " giay", 120, 62, 6);
}

void handleButtons() {
  if (digitalRead(BUTTON_LEFT) == LOW) {
    colorIndex = (colorIndex + 1) % 4;
    drawFrame();
    drawStatus();
    delay(220);
  }

  if (digitalRead(BUTTON_RIGHT) == LOW) {
    startMs = millis();
    drawStatus();
    delay(220);
  }
}

void setup() {
  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT_PULLUP);
  pinMode(TFT_BACKLIGHT, OUTPUT);
  digitalWrite(TFT_BACKLIGHT, HIGH);

  tft.init();
  tft.setRotation(1);
  tft.setTextFont(2);

  startMs = millis();
  drawFrame();
  drawStatus();
}

void loop() {
  handleButtons();

  if (millis() - lastUpdateMs >= UPDATE_INTERVAL_MS) {
    lastUpdateMs = millis();
    drawStatus();
  }
}
