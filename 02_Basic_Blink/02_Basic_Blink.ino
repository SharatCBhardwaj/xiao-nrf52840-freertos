#include <Arduino.h>
#include <Adafruit_TinyUSB.h> // Keeps your USB driver active and stable

// Function prototype
void blinkTask(void *pvParameters);

void setup()
{
    // Configure hardware pins FIRST in setup
    pinMode(LED_BUILTIN, OUTPUT);

    // Create the task
    xTaskCreate(
        blinkTask,
        "Blink",
        256,        // Stack size in words
        NULL,       // Parameters
        1,          // Priority
        NULL        // Task Handle
    );
}

void loop()
{
    // Leave loop completely empty. 
    // Putting vTaskDelay here is unnecessary because the underlying
    // Arduino loop task will just waste cycles scheduling itself.
}

void blinkTask(void *pvParameters)
{
    (void) pvParameters; // Prevent unused parameter compiler warning

    while (1)
    {
        // Safe, cross-compatible toggle method
        digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        
        // Yield block
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}