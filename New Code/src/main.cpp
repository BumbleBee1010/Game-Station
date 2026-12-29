#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "SparkFunLSM6DS3.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
LSM6DS3 myIMU(I2C_MODE, 0x6B);

const int leftDPadPin = D0;
const int rightDPadPin = D1;
const int faderPin = D2;

void setup() {
  Serial.begin(115200);
  Wire.begin(D4, D5);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  myIMU.begin();

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  int leftVal = analogRead(leftDPadPin);
  int rightVal = analogRead(rightDPadPin);
  int faderVal = analogRead(faderPin);
  int faderPct = map(faderVal, 0, 4095, 0, 100);

  float tiltX = myIMU.readFloatAccelX();
  float tiltY = myIMU.readFloatAccelY();

  display.clearDisplay();

  display.setCursor(0, 0);
  display.print("L:");
  display.print(leftVal);
  display.print(" R:");
  display.print(rightVal);

  display.setCursor(0, 11);
  display.print("Slider: ");
  display.print(faderPct);
  display.print("%");

  display.setCursor(0, 22);
  display.print("X:");
  display.print(tiltX, 2);
  display.print(" Y:");
  display.print(tiltY, 2);

  display.display();
  delay(50);
}
