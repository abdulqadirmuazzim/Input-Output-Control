#include <Arduino.h>

const int LED_PIN = 2;
const int BUTTON_PIN = 5;
const unsigned long DEBOUNCE_MS = 30;

int buttonState = HIGH;
int lastButtonReading = HIGH;
unsigned long lastDebounceTime = 0;
bool ledState = false;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  digitalWrite(LED_PIN, LOW);

  buttonState = digitalRead(BUTTON_PIN);
  lastButtonReading = buttonState;
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
    lastButtonReading = reading;
  }

  if (millis() - lastDebounceTime >= DEBOUNCE_MS &&
      reading != buttonState) {
    buttonState = reading;
    if (buttonState == LOW) {
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    }
  }
}

