# Seeed Studio XIAO nRF52840 - FreeRTOS Learnings 🚀

Welcome to my embedded software repository! This project tracks my hands-on journey learning **Real-Time Operating Systems (RTOS)** using the powerful, single-core **Seeed Studio XIAO nRF52840** development board. 

The goal of this repository is to document foundational to advanced multitasking concepts, low-power optimization, and deterministic thread scheduling.

---

## 🛠️ Hardware & Development Environment
* **Microcontroller:** Seeed Studio XIAO nRF52840 (ARM Cortex-M4F @ 64MHz)
* **Framework:** Arduino IDE / Adafruit nRF52 Board Support Package (BSP)
* **USB Stack:** Adafruit TinyUSB (*Required for native USB CDC Serial functionality*)
* **RTOS Engine:** Native FreeRTOS implementation integrated directly into the core BSP

---

## 📁 Repository Map & Core Concepts Learned

Every folder represents a specific milestone in understanding RTOS concepts:

### 📑 [01_Hello_World](./01_Hello_World/)
* **Focus:** Environment validation and USB configuration.
* **Core Concepts:** Activating the Adafruit TinyUSB driver stack to ensure stable hardware serial monitoring over the native USB port.

### 📑 [02_Basic_Blink](./02_Basic_Blink/)
* **Focus:** Introduction to the FreeRTOS Scheduler.
* **Core Concepts:** * Spawning a standalone execution thread using `xTaskCreate()`.
  * Shifting hardware initialization (`pinMode()`) safely into `setup()`.
  * Replacing CPU-blocking delays with non-blocking, tick-aware `vTaskDelay()` routines.

### 📑 [03_RGB_Cycle](./03_RGB_Cycle/)
* **Focus:** Native board hardware mapping.
* **Core Concepts:** Target-specific hardware handling using integrated board macros (`LED_RED`, `LED_GREEN`, `LED_BLUE`) to orchestrate state cycles inside a dedicated thread wrapper for common-anode circuitry.

### 📑 [04_Blink_And_Serial](./04_Blink_And_Serial/)
* **Focus:** Time-slicing and task stack tuning.
* **Core Concepts:** * Running concurrent tasks under equal scheduling priority.
  * Deep-dive into memory allocation—calculating stack buffers in 32-bit *words* rather than bytes.
  * Understanding how heavy library features (like string manipulation in `Serial.print`) increase stack consumption requirements.

---

## 🚀 Future Roadmap & Advanced Implementation Goals

As this repository evolves, I will be adding advanced structural concepts:
1. 🔄 **FreeRTOS Queues:** Safely passing data arrays and sensor values between independent tasks without memory race conditions.
2. 🔒 **Binary & Counting Semaphores:** Synchronizing multi-thread events and sharing critical hardware buses (I2C/SPI) smoothly.
3. 💤 **Low-Power Tickless Idle:** Forcing the nRF52840's hardware sleep states during `vTaskDelay()` blocks to maximize battery life.

---
*Maintained with care as part of my continuous learning in embedded systems architecture.*
