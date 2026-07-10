#include <Arduino.h>
#include <Adafruit_TinyUSB.h> // Keeps your USB driver active and stable

// Function prototype
void rgbTask(void *pvParameters);

void setup()
{
    // Configure the built-in RGB pins FIRST in setup
    // Using the built-in board constants automatically assigns the correct pins
    pinMode(LED_RED, OUTPUT);
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_BLUE, OUTPUT);

    // Ensure all LEDs start turned OFF (HIGH = Off for Common Anode)
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, HIGH);

    // Create the RGB control task
    xTaskCreate(
        rgbTask,
        "RGB_Cycle",
        256,        // Stack size in words
        NULL,       // Parameters
        1,          // Priority
        NULL        // Task Handle
    );
}

void loop()
{
    // Leave completely empty when using FreeRTOS on this architecture
}

void rgbTask(void *pvParameters)
{
    (void) pvParameters; // Prevent compiler warning

    while (1)
    {
        // 1. Red ON
        digitalWrite(LED_RED, LOW);
        digitalWrite(LED_GREEN, HIGH);
        digitalWrite(LED_BLUE, HIGH);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // 2. Green ON
        digitalWrite(LED_RED, HIGH);
        digitalWrite(LED_GREEN, LOW);
        digitalWrite(LED_BLUE, HIGH);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // 3. Blue ON
        digitalWrite(LED_RED, HIGH);
        digitalWrite(LED_GREEN, HIGH);
        digitalWrite(LED_BLUE, LOW);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}