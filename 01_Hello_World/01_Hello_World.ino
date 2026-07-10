#include <Adafruit_TinyUSB.h> // Required for standard non-mbed core serial

void setup() {
  Serial.begin(115200);
  while (!Serial);      // Halt execution until Serial Monitor window opens
  
  Serial.println("XIAO nRF52840 TinyUSB Serial Connected!");
}

void loop() {
  Serial.println("Hello World");
  delay(1000);
}