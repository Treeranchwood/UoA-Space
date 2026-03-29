#include <Arduino.h>

int sensorPin = A0;   // Analog input
int ledPin = 11;      // Analog output for LED
float brightness = 0; // Brightness controller
float vOutPeak = 3.8; // Roughly 778 in ADC units

void setup() {  
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int rawValue = analogRead(sensorPin);
  
  // 1. Calculate how far we are from the center (using your 512 baseline)
  int diffFromCenter = abs(rawValue - 512);
  int threshold = 200; 

  // 2. Logic check: Are we far enough away from the center to turn on?
  if (diffFromCenter > threshold) { 

    // 3. FIXED MATH:
    // We subtract threshold so brightness starts at 0.
    // We use (long) to prevent the math from "breaking" if the number gets too big.
    long calculation = ((long)(diffFromCenter - threshold) * 255) / 66; 

    // 4. THE SAFETY NET:
    // analogWrite ONLY accepts 0-255. This keeps the number in that range.
    brightness = constrain(calculation, 0, 255);

    analogWrite(ledPin, (int)brightness);

  } else {
    // turn pin OFF when within the "deadzone"
    brightness = 0;
    analogWrite(ledPin, 0);
  }

  // Debugging so you can see why it's on or off
  Serial.print("Raw: "); Serial.print(rawValue);
  Serial.print(" | Brightness: "); Serial.println(brightness);

  delay(10); 
}