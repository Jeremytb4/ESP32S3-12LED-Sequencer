# ESP32S3 12 LED Sequencer

A simple Arduino sketch for the ESP32S3 that controls 12 LEDs via serial input.

## Features

- Serial input control via XX.XX format (0.00 to 5.00)
- Only one LED lights up at a time
- LED position progresses along the chain as input value changes
- Real-time feedback on Serial Monitor

## Hardware Setup

### GPIO Pin Mapping
The LEDs are connected to the following GPIO pins:
- LED 1: GPIO 0
- LED 2: GPIO 1
- LED 3: GPIO 2
- LED 4: GPIO 3
- LED 5: GPIO 4
- LED 6: GPIO 5
- LED 7: GPIO 6
- LED 8: GPIO 7
- LED 9: GPIO 8
- LED 10: GPIO 9
- LED 11: GPIO 10
- LED 12: GPIO 11

*Note: You can adjust these pin mappings in the `ledPins[]` array at the top of the sketch.*

## Usage

1. Upload the sketch to your ESP32S3
2. Open the Serial Monitor (115200 baud)
3. Enter values as XX.XX format:
   - **5.00** = 1st LED on
   - **4.17** ≈ 2nd LED on
   - **2.50** ≈ 6th/7th LED on
   - **0.00** = 12th LED on

## Serial Commands

- Send a value (0.00 to 5.00) followed by Enter
- Use backspace to correct input
- The active LED will update immediately

## Customization

To change GPIO pins, modify the `ledPins[]` array:

```cpp
const int ledPins[NUM_LEDS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
```
