import os

# Content for the README.md 
readme_content = """# Hardware Telemetry Interface (Arduino/ESP32)

This repository contains the embedded C++ firmware for a physical telemetry dashboard. The system is designed to consume real-time data via Serial communication and render it onto an I2C-based OLED display.

## Technical Specifications

* **Microcontroller:** Arduino Uno (ATMega328P) / ESP32.
* **Display:** SSD1306 0.96" OLED (128x64 pixels).
* **Protocol:** I2C (Inter-Integrated Circuit).
* **Communication:** Serial UART.
* **Baud Rate:** 115200 bps.

## Architecture & Logic

### 1. Serial Communication Contract
The firmware operates on a simple line-buffered protocol. It listens to the Serial RX port and expects data in the following format:
* **Payload:** String (e.g., `"120.50"`).
* **Terminator:** Newline character (`\\n`).

### 2. Memory Management (Static Allocation)
To ensure high stability on resource-constrained devices (like the Arduino Uno's 2KB RAM), the system avoids dynamic memory allocation (`String` objects). 
* It uses fixed-size `char` arrays (C-Strings).
* Incoming bytes are streamed directly into a circular-like buffer.
* Data is only transferred to the display buffer once the terminator (`\\n`) is detected, preventing "flickering" or partial data rendering.

### 3. Non-Blocking Execution Loop
The firmware implements a **Main Loop State Machine** to avoid CPU starvation:
* **Serial Draining:** The Serial buffer is polled and drained every loop cycle.
* **Display Refresh Control:** Instead of using blocking `delay()`, the system uses `millis()` to enforce a controlled refresh rate (e.g., 10 FPS). This ensures the microcontroller remains responsive to incoming Serial data even while the I2C bus is busy.

## Hardware Wiring (Arduino Uno)

| Component Pin | Arduino Pin | Description |
| :--- | :--- | :--- |
| **VCC** | 5V / 3.3V | Power Supply |
| **GND** | GND | Ground |
| **SDA** | A4 | I2C Data Line |
| **SCL** | A5 | I2C Clock Line |

## Dependencies

The project relies on the following Adafruit libraries (managed via PlatformIO):
* `adafruit/Adafruit SSD1306`
* `adafruit/Adafruit GFX Library`
"""

# Saving the file
file_path = "README.md"
with open(file_path, "w", encoding="utf-8") as f:
    f.write(readme_content)

print(f"File {file_path} created successfully.")