#include "HX711.h"

// HX711 circuit wiring
const int LOADCELL_DOUT_PIN = 3;
const int LOADCELL_SCK_PIN = 4;
const int BUTTON_PIN = 2;

HX711 scale;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  
  // Optional: scale.set_scale(INSERT_CALIBRATION_FACTOR_HERE);
  scale.tare(); // Reset the scale to 0
  scale.set_scale(73.419567);
}

void loop() {
  // Wait for button press (Pin goes LOW when pressed)
  if (digitalRead(BUTTON_PIN) == LOW) {
    Serial.println("START");
    
    unsigned long startTime = millis();
    // Run for 30 seconds (30000 ms)
    while (millis() - startTime < 30000) {
      if (scale.is_ready()) {
        float reading = scale.get_units();
        Serial.println(reading);
      }
    }
    Serial.println("END");
    while(true); // Stop execution until reset
  }
}