#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>

#define NEOPIXEL_PIN 6
#define NUM_PIXELS 24
#define ALARM_OUT_PIN 2
#define BUZZER_PIN 8
#define TEMP_PIN A0
#define POT_PIN A1
#define HUMID_PIN A2

#define SMOOTH_SAMPLES 5
#define MOISTURE_RAW_MAX 876
#define THRESHOLD_MIN 20
#define THRESHOLD_MAX 40

LiquidCrystal_I2C lcd(32, 16, 2);
Adafruit_NeoPixel ring(NUM_PIXELS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

byte happyIcon[8] = {0b00000, 0b01010, 0b01010, 0b00000, 0b10001, 0b01110, 0b00000, 0b00000};
byte sunIcon[8] = {0b00100, 0b10101, 0b01110, 0b11011, 0b01110, 0b10101, 0b00100, 0b00000};
byte dropIcon[8] = {0b00100, 0b00100, 0b01010, 0b01010, 0b10001, 0b10001, 0b01110, 0b00000};
byte degreeIcon[8] = {0b00110, 0b01001, 0b01001, 0b00110, 0b00000, 0b00000, 0b00000, 0b00000};
byte iceIcon[8] = {0b00100, 0b10101, 0b01110, 0b11111, 0b01110, 0b10101, 0b00100, 0b00000};

int previousState = -1;

void playSound() {
  tone(BUZZER_PIN, 440, 50);
  delay(100);
  tone(BUZZER_PIN, 550, 50);
}

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, happyIcon);
  lcd.createChar(1, sunIcon);
  lcd.createChar(2, dropIcon);
  lcd.createChar(3, degreeIcon);
  lcd.createChar(4, iceIcon);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(ALARM_OUT_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(ALARM_OUT_PIN, LOW);

  ring.begin();
  ring.setBrightness(150);
  ring.clear();
  ring.show();

  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {
  int tempC = (analogRead(TEMP_PIN) * (5.0 / 1023.0) - 0.5) * 100;
  int potRaw = analogRead(POT_PIN);
  int threshold = map(potRaw, 0, 1023, THRESHOLD_MIN, THRESHOLD_MAX);

  long humidSum = 0;
  for (int i = 0; i < SMOOTH_SAMPLES; i++) {
    humidSum += analogRead(HUMID_PIN);
    delay(10);
  }
  int humidity = constrain(map(humidSum / SMOOTH_SAMPLES, 0, MOISTURE_RAW_MAX, 0, 100), 0, 100);

  lcd.setCursor(0, 0);
  lcd.print("Temp: "); lcd.print(tempC); lcd.write(byte(3)); lcd.print("C    ");
  lcd.setCursor(0, 1);
  lcd.print("Humid: "); lcd.print(humidity); lcd.print("%    ");

  int currentState = 0;
  if (tempC < 0) currentState = 2;
  else if (humidity > 70 || tempC > threshold) currentState = 1;

  if (currentState != previousState) {
    lcd.setCursor(15, 0);
    if (currentState == 2) lcd.write(byte(4));
    else if (currentState == 1) lcd.write(humidity > 70 ? byte(2) : byte(1));
    else lcd.write(byte(0));

    if (currentState != 0) {
      playSound();
    }
    
    previousState = currentState;
  }

  if (currentState != 0) {
    digitalWrite(ALARM_OUT_PIN, HIGH);
    if (currentState == 2) {
      for(int i = 0; i < NUM_PIXELS; i++) ring.setPixelColor(i, ring.Color(0, 255, 255));
    } else {
      for(int i = 0; i < NUM_PIXELS; i++) ring.setPixelColor(i, ring.Color(255, 0, 0));
    }
    ring.show();
  } else {
    digitalWrite(ALARM_OUT_PIN, LOW);
    for(int i = 0; i < NUM_PIXELS; i++) ring.setPixelColor(i, ring.Color(0, 255, 0));
    ring.show();
  }

  delay(150);
}