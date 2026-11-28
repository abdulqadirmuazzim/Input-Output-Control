#include <Arduino.h>

const int buttonPin = 5;
const int ledPin = 2;

int buttonState = HIGH;
bool ledState = false;


void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);

  digitalWrite(ledPin, LOW);

  buttonState = digitalRead(buttonPin);

}

void loop() {
  int reading = digitalRead(buttonPin);

  if (buttonState != reading){
    buttonState = reading;
    
    if (buttonState == LOW){
      ledState = !ledState;
      digitalWrite(ledPin, ledState? HIGH : LOW);
    }
  }
  
}

