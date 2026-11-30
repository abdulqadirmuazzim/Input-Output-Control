# Input & Output control - Intelligent AI

## Introduction

This project demonstrates a simple microcontroller input-and-output system: a push button controls an LED, turning it on or off with each press. One Arduino sketch was written and built, then the same generated HEX file was used in separate Proteus simulations of an Arduino Uno and an ESP32. The pin connections used in the sketch were available in both board models.

## Simulation software

The circuit simulations were created with **Proteus 8 Professional**, an electronic design and simulation application. Proteus lets you place virtual components, connect them as a circuit, and run a simulation using firmware on supported microcontroller models. This made it possible to test the button and LED behavior without building the physical circuit.

## Tools and procedure

1. Installed the Proteus libraries for the Arduino and ESP32 board models.
   <br>
2. In Proteus, placed the components for the circuit by searching for then in the place tool section and selecting them, then I draged the components from the place sidebar. These include the microcontroller, push button, an LED and a resistor, then connected them according to the design.
   <br>
3. Wrote one Arduino sketch in Visual Studio Code using PlatformIO. The sketch used pins available in both Proteus board models.
   <br>
4. Built the sketch once with PlatformIO and obtained the generated HEX file.
   <br>
5. Loaded that same HEX file into the Arduino Uno and ESP32 models in Proteus.
   <br>
6. Ran each board simulation separately and checked that pressing the button toggled the LED.

## Firmware Code

The button is connected between pin 5 and GND, and the LED is connected to pin 2. `INPUT_PULLUP` enables the Arduino's internal pull-up resistor, so the button reads `LOW` when pressed. Each press toggles the LED state.

```cpp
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
```

### How the code works

- `#include <Arduino.h>` makes the Arduino core declarations available to the sketch, including functions such as `pinMode()`, `digitalRead()`, and `digitalWrite()`, and constants such as `HIGH` and `LOW`.
- `buttonPin` and `ledPin` name the pins used for the button and LED. `buttonState` remembers the last button reading, while `ledState` remembers whether the LED should be on.
- In `setup()`, `pinMode(buttonPin, INPUT_PULLUP)` configures pin 5 as an input and enables the microcontroller's internal pull-up resistor. With the button wired between pin 5 and GND, the unpressed button reads `HIGH` and the pressed button reads `LOW`. This gives the input a defined value when the button is open.
- `pinMode(ledPin, OUTPUT)` configures pin 2 to control the LED. `digitalWrite(ledPin, LOW)` starts with the LED off, and `buttonState = digitalRead(buttonPin)` records the button's initial reading.
- In `loop()`, `digitalRead(buttonPin)` checks the button repeatedly. The first `if` detects when the reading changes; the inner `if` responds only when that new reading is `LOW` (a press). `ledState = !ledState` flips the saved LED state, and `digitalWrite()` applies that state to the LED.

## Simulation Video

![Simulation](./static/demo-vid.gif)

### Arduino — LED off

![Arduino off](./static/Arduino-off.png)

### Arduino — LED on

![Arduino off](./static/Arduino-on.png)


### ESP32 — LED off

![Arduino off](./static/ESP-off.png)


### ESP32 — LED on

![Arduino on](./static/ESP-on.png)
