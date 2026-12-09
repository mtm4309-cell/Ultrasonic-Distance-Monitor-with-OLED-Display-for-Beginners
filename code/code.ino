
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const byte TRIG_PIN = 10;
const byte ECHO_PIN = 11;

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;
constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;
constexpr float STOP_DISTANCE_CM = 5.0f;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void showMessage(const __FlashStringHelper *message) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(message);
  display.display();
}

void drawStopSign() {
  const int16_t cx = 64;
  const int16_t cy = 32;
  const int16_t r = 29;
  const int16_t inset = 12;

  const int16_t x[8] = {
    cx-r+inset, cx+r-inset, cx+r, cx+r,
    cx+r-inset, cx-r+inset, cx-r, cx-r
  };

  const int16_t y[8] = {
    cy-r, cy-r, cy-r+inset, cy+r-inset,
    cy+r, cy+r, cy+r-inset, cy-r+inset
  };

  for (byte i = 0; i < 8; ++i) {
    byte j = (i + 1) % 8;
    display.drawLine(x[i], y[i], x[j], y[j], SSD1306_WHITE);
  }

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(40, 25);
  display.print(F("STOP"));
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.begin(9600);
  Serial.println(F("Ultrasonic Distance Monitor"));
  Serial.println(F("---------------------------"));

  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("OLED initialization failed!"));
    while (true) {
      delay(100);
    }
  }

  showMessage(F("Ultrasonic distance"));
  delay(800);
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  const unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  display.clearDisplay();

  if (duration == 0) {
    Serial.println(F("No echo detected"));

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(0, 24);
    display.println(F("No echo"));

  } else {
    const float distanceCm = duration * 0.0343f / 2.0f;

    // Serial Monitor output
    Serial.print(F("Distance: "));
    Serial.print(distanceCm, 1);
    Serial.println(F(" cm"));

    if (distanceCm <= STOP_DISTANCE_CM) {
      drawStopSign();
      Serial.println(F("WARNING: STOP!"));
    } else {
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(0, 0);
      display.println(F("Distance"));

      display.setTextSize(2);
      display.setCursor(0, 24);
      display.print(distanceCm, 1);
      display.println(F(" cm"));
    }
  }

  display.display();
  delay(100);
}


