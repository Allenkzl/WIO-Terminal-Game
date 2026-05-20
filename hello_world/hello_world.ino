#include <TFT_eSPI.h>

TFT_eSPI tft;

void setup() {
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(40, 90);
  tft.println("Hello World");

  Serial.println("Hello World displayed on Wio Terminal");
}

void loop() {
}
