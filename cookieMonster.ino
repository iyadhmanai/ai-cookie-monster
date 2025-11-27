#include <Wire.h>
#include "rgb_lcd.h"

// === LCD ===
rgb_lcd lcd;

// === Stepper pins ===
const int in1 = 8;
const int in2 = 9;
const int in3 = 10;
const int in4 = 11;

// === Buttons ===
const int buttonCW = 2;    // clockwise
const int buttonCCW = 3;   // counterclockwise
const int buttonLCD = 4;   // LCD message button (NO)
const int buttonLED = A0;  // LED cycle button (YES)

// === Stepper sequence (full-step) ===
const uint8_t seqFull[4][4] = {
  { 1, 1, 0, 0 },
  { 0, 1, 1, 0 },
  { 0, 0, 1, 1 },
  { 1, 0, 0, 1 }
};

int currentStep = 0;
int stepDelay = 2;  // faster motor rotation

// === LEDs ===
const int ledPins[5] = { 5, 6, 7, 12, 13 };
int ledIndex = 0;
bool lastLedButtonState = HIGH;

void setup() {
  // Stepper pins
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Buttons
  pinMode(buttonCW, INPUT_PULLUP);
  pinMode(buttonCCW, INPUT_PULLUP);
  pinMode(buttonLCD, INPUT_PULLUP);
  pinMode(buttonLED, INPUT_PULLUP);

  // LEDs OFF
  for (int i = 0; i < 5; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  // Stepper coils off
  setOutputs(0, 0, 0, 0);

  // LCD setup
  lcd.begin(16, 2);
  lcd.setRGB(0, 128, 255);
  lcd.setCursor(0, 0);
  lcd.print("Hey there");
  lcd.setCursor(0, 1);
  lcd.print("Feed me!");
}

void loop() {
  bool cw = digitalRead(buttonCW) == LOW;
  bool ccw = digitalRead(buttonCCW) == LOW;
  bool lcdBtn = digitalRead(buttonLCD) == LOW;
  bool ledBtn = digitalRead(buttonLED) == LOW;

  // === Stepper manual control ===
  if (cw && !ccw) stepCW();
  else if (ccw && !cw) stepCCW();
  else {
    setOutputs(0, 0, 0, 0);
    delay(2);
  }

  // === LCD button (NO) ===
  if (lcdBtn) {
    lcd.clear();
    lcd.setRGB(255, 0, 0);
    lcd.setCursor(0, 0);
    lcd.print("Permission to");
    lcd.setCursor(0, 1);
    lcd.print("press DENIED.");
    delay(2000);
    lcd.clear();
    lcd.setRGB(0, 64, 128);
    lcd.setCursor(0, 0);
    lcd.print("Hey there");
    lcd.setCursor(0, 1);
    lcd.print("Feed me!");
  }

  // === LED button (YES) ===
  if (lastLedButtonState == HIGH && ledBtn == LOW) {
    if (ledIndex < 5) {
      digitalWrite(ledPins[ledIndex], HIGH);
      ledIndex++;

      int triesLeft = 5 - ledIndex;
      lcd.clear();
      lcd.setRGB(255, 255, 0);
      lcd.setCursor(0, 0);
      if (triesLeft == 1) lcd.print("1 step left");
      else {
        lcd.print(triesLeft);
        lcd.print(" steps");
      }
      lcd.setCursor(0, 1);
      lcd.print("until bias");
      delay(1500);

      if (triesLeft > 0) {
        lcd.clear();
        lcd.setRGB(0, 128, 255);
        lcd.setCursor(0, 0);
        lcd.print("Hey there");
        lcd.setCursor(0, 1);
        lcd.print("Feed me!");
      }
    }

    // === GAME OVER ===
    if (ledIndex >= 5) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("I'm totally");
      lcd.setCursor(0, 1);
      lcd.print("biased");

      unsigned long startTime = millis();

      // --- Celebration: bulbs + LCD blink + stepper spin ---
      while (millis() - startTime < 5000) {
        // Random LCD color
        int r = random(0, 256);
        int g = random(0, 256);
        int b = random(0, 256);
        lcd.setRGB(r, g, b);

        // Bulbs ON
        for (int j = 0; j < 5; j++) digitalWrite(ledPins[j], HIGH);

        // Stepper spins quickly
        for (int k = 0; k < 100; k++) stepCW();

        delay(40);  // shorter blink ON time

        // Bulbs OFF + LCD black
        lcd.setRGB(0, 0, 0);
        for (int j = 0; j < 5; j++) digitalWrite(ledPins[j], LOW);

        for (int k = 0; k < 100; k++) stepCW();

        delay(40);  // shorter blink OFF time
      }

      // --- Restart sequence ---
      lcd.clear();
      lcd.setRGB(0, 128, 64);
      lcd.setCursor(0, 0);
      lcd.print("restarting...");
      delay(800);

      // All bulbs ON first
      for (int i = 0; i < 5; i++) digitalWrite(ledPins[i], HIGH);
      delay(300);

      // Turn bulbs OFF one by one
      for (int i = 4; i >= 0; i--) {
        digitalWrite(ledPins[i], LOW);
        delay(400);
      }

      ledIndex = 0;

      // Restore LCD default
      lcd.clear();
      lcd.setRGB(0, 128, 255);
      lcd.setCursor(0, 0);
      lcd.print("Hey there");
      lcd.setCursor(0, 1);
      lcd.print("Feed me!");
    }

    delay(200);  // debounce
  }

  lastLedButtonState = ledBtn;
}

// === Helper functions ===
void setOutputs(int a, int b, int c, int d) {
  digitalWrite(in1, a);
  digitalWrite(in2, b);
  digitalWrite(in3, c);
  digitalWrite(in4, d);
}

void stepCW() {
  currentStep = (currentStep + 1) % 4;
  setOutputs(seqFull[currentStep][0], seqFull[currentStep][1],
             seqFull[currentStep][2], seqFull[currentStep][3]);
  delay(stepDelay);
}

void stepCCW() {
  currentStep = (currentStep - 1 + 4) % 4;
  setOutputs(seqFull[currentStep][0], seqFull[currentStep][1],
             seqFull[currentStep][2], seqFull[currentStep][3]);
  delay(stepDelay);
}
