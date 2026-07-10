#include <Arduino.h>
#include <Adafruit_TinyUSB.h> // Explicitly includes the USB Serial driver
// Task handles (used to track or manage the tasks if needed)
TaskHandle_t blinkTaskHandle = NULL;
TaskHandle_t serialTaskHandle = NULL;

// Function prototypes for our tasks
void vBlinkTask(void *pvParameters);
void vSerialTask(void *pvParameters);

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10); // Wait for serial monitor to open

  pinMode(LED_BUILTIN, OUTPUT);

  Serial.println("Initializing FreeRTOS Tasks...");

  // Create Task 1: Blinking the LED
  xTaskCreate(
    vBlinkTask,       // Function that implements the task
    "Blink Task",     // Text name for the task (for debugging)
    256,              // Stack size in words (not bytes! 256 words = 1024 bytes)
    NULL,             // Parameter passed into the task
    1,                // Task priority (1 is low, higher numbers = higher priority)
    &blinkTaskHandle  // Task handle
  );

  // Create Task 2: Printing to Serial
  xTaskCreate(
    vSerialTask,
    "Serial Task",
    512,              // Larger stack size because Serial.print requires more memory
    NULL,
    1,                // Same priority, so they will time-slice
    &serialTaskHandle
  );

  // Note: On the nRF52840, vTaskStartScheduler() is called automatically behind the scenes!
}

void loop() {
  // Leave loop() completely empty when using FreeRTOS on nRF52.
  // The scheduler takes over entirely.
}

// --- Task Implementations ---

void vBlinkTask(void *pvParameters) {
  (void) pvParameters; // Prevent compiler warning for unused parameter

  for (;;) { // Tasks must run in an infinite loop
    digitalWrite(LED_BUILTIN, LOW);  // On the XIAO, LOW usually turns ON the LED
    vTaskDelay(pdMS_TO_TICKS(500));  // Delay for 500ms without blocking other tasks
    digitalWrite(LED_BUILTIN, HIGH); // OFF
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void vSerialTask(void *pvParameters) {
  (void) pvParameters;

  for (;;) {
    Serial.println("Hello from FreeRTOS Serial Task!");
    vTaskDelay(pdMS_TO_TICKS(2000)); // Print every 2 seconds
  }
}