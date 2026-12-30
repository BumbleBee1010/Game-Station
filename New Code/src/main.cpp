#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_LSM6DS3.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_LSM6DS3 lsm6ds3;

const int leftDPadPin = 0;
const int rightDPadPin = 1;
const int faderPin = 2;

String readLeftDPad(int val) {
  if (val < 300) return "NONE";
  if (val < 895) return "SW4";
  if (val < 1470) return "SW3";
  if (val < 2100) return "SW2";
  return "SW1";
}

String readRightDPad(int val) {
  if (val < 300) return "NONE";
  if (val < 895) return "SW5";
  if (val < 1470) return "SW6";
  if (val < 2100) return "SW7";
  return "SW8";
}

void setup() {
  Serial.begin(115200);
  Wire.begin(22, 23);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  lsm6ds3.begin_I2C(0x6A);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  int leftVal = analogRead(leftDPadPin);
  int rightVal = analogRead(rightDPadPin);
  int faderVal = analogRead(faderPin);
  int faderPct = constrain(map(faderVal, 0, 3280, 0, 100), 0, 100);

  String leftBtn = readLeftDPad(leftVal);
  String rightBtn = readRightDPad(rightVal);

  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;
  lsm6ds3.getEvent(&accel, &gyro, &temp);

  display.clearDisplay();

  display.setCursor(0, 0);
  display.print("L:");
  display.print(leftBtn);
  display.print(" R:");
  display.print(rightBtn);

  display.setCursor(0, 11);
  display.print("Slider: ");
  display.print(faderPct);
  display.print("%");

  display.setCursor(0, 22);
  display.print("X:");
  display.print(accel.acceleration.x, 1);
  display.print(" Y:");
  display.print(accel.acceleration.y, 1);

  display.display();
  delay(50);
}
