#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_LSM6DS3.h>
#include <math.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_LSM6DS3 lsm6ds3;

const int leftDPadPin = 0;
const int rightDPadPin = 1;
const int faderPin = 2;

String readLeftDPad(int val) {
  if (val < 300) return "NONE";
  if (val < 895) return "LEFT";
  if (val < 1470) return "DOWN";
  if (val < 2100) return "RIGHT";
  return "UP";
}

String readRightDPad(int val) {
  if (val < 300) return "NONE";
  if (val < 895) return "A";
  if (val < 1470) return "B";
  if (val < 2100) return "C";
  return "D";
}

void printCentered(String text, int y, int size) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(size);
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, y);
  display.print(text);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(22, 23);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  lsm6ds3.begin_I2C(0x6A);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  int leftVal = analogRead(leftDPadPin);
  int rightVal = analogRead(rightDPadPin);
  int faderVal = analogRead(faderPin);
  int faderPct = 0;
  if (faderVal >= 3181) {
    faderPct = constrain(map(faderVal, 3300, 3181, 0, 10), 0, 10);
  } else {
    faderPct = constrain(map(faderVal, 3181, 40, 10, 100), 10, 100);
  }

  String leftBtn = readLeftDPad(leftVal);
  String rightBtn = readRightDPad(rightVal);

  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;
  lsm6ds3.getEvent(&accel, &gyro, &temp);

  int pitch = constrain((int)round(accel.acceleration.x * 9.18), -90, 90);
  int roll = constrain((int)round(accel.acceleration.y * 9.18), -90, 90);

  String line1 = "L:" + leftBtn + " R:" + rightBtn;
  String line2 = "S:" + String(faderPct) + "% X:" + String(pitch) + " Y:" + String(roll);

  display.clearDisplay();
  printCentered("Controller 1", 0, 1);
  printCentered(line1, 12, 1);
  printCentered(line2, 24, 1);
  display.display();

  delay(50);
}
