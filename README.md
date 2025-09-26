# TomStick

[![PlatformIO Registry](https://badges.registry.platformio.org/packages/dhanabhon/library/TomStick.svg)](https://registry.platformio.org/libraries/dhanabhon/TomStick) [![License](https://img.shields.io/badge/license-MIT-brightgreen.svg)](https://opensource.org/licenses/MIT)

A comprehensive Arduino library for precise joystick control with directional detection and customizable dead zones.

Take control of your joystick with ease using the TomStick library - the ultimate solution for precise axis control, directional detection, and smooth analog input handling on Arduino platforms.

## Features

- **8-Direction Detection**: Supports all cardinal and diagonal directions (UP, DOWN, LEFT, RIGHT, UP-LEFT, UP-RIGHT, DOWN-LEFT, DOWN-RIGHT)
- **Automatic Calibration**: Intelligent center position detection for accurate readings
- **Customizable Dead Zone**: Adjustable threshold to eliminate jitter and unwanted movements
- **Raw Value Access**: Direct access to both calibrated and raw analog readings
- **State Monitoring**: Real-time access to joystick position and configuration
- **Comprehensive Documentation**: Full API documentation with examples
- **Memory Efficient**: Optimized for minimal memory footprint

## Quick Start

### Basic Setup

```cpp
#include <TomStick.h>

#define JOYSTICK_X_PIN A0
#define JOYSTICK_Y_PIN A1

TomStick joystick(JOYSTICK_X_PIN, JOYSTICK_Y_PIN);

void setup() {
    Serial.begin(115200);

    // Initialize the joystick
    joystick.begin();

    // Calibrate center position (keep joystick centered)
    joystick.calibrate();

    // Optional: adjust dead zone (default: 50)
    joystick.setDeadZoneThreshold(60);
}

void loop() {
    TomStick::Direction direction = joystick.onMove();

    switch (direction) {
        case TomStick::CENTER:
            Serial.println("CENTER");
            break;
        case TomStick::UP:
            Serial.println("UP");
            break;
        case TomStick::DOWN:
            Serial.println("DOWN");
            break;
        case TomStick::LEFT:
            Serial.println("LEFT");
            break;
        case TomStick::RIGHT:
            Serial.println("RIGHT");
            break;
        case TomStick::UP_LEFT:
            Serial.println("UP-LEFT");
            break;
        case TomStick::UP_RIGHT:
            Serial.println("UP-RIGHT");
            break;
        case TomStick::DOWN_LEFT:
            Serial.println("DOWN-LEFT");
            break;
        case TomStick::DOWN_RIGHT:
            Serial.println("DOWN-RIGHT");
            break;
        default:
            Serial.println("UNKNOWN");
            break;
    }

    delay(50);
}
```

## API Reference

### Constructor
```cpp
TomStick(uint8_t x_pin, uint8_t y_pin)
```
Create a TomStick instance with specified analog pins.

### Core Methods
```cpp
void begin()                        // Initialize joystick
void calibrate()                    // Calibrate center position
Direction onMove()                  // Get current direction
void setDeadZoneThreshold(int threshold)  // Set dead zone (0-512)
```

### Reading Values
```cpp
int readRawAxisX() const           // Get raw X-axis value (0-1023)
int readRawAxisY() const           // Get raw Y-axis value (0-1023)
int getCenterX() const             // Get calibrated X center
int getCenterY() const             // Get calibrated Y center
int getDeadZoneThreshold() const   // Get current threshold
```

### Access Current State
```cpp
joystick.joystickInfo.AxisX        // Current calibrated X value
joystick.joystickInfo.AxisY        // Current calibrated Y value
joystick.joystickInfo.DeadZoneThreshold  // Current threshold
```

## Examples

The library includes three comprehensive examples:

- **BasicControl.ino**: Reading axis values with calibration
- **BasicDirectionalControl.ino**: Simple directional detection
- **AdvancedControl.ino**: Advanced features including dynamic threshold adjustment and statistics

## Installation

### PlatformIO
```
lib_deps = dhanabhon/TomStick
```

### Arduino IDE
1. Download the library from the Arduino Library Manager
2. Search for "TomStick" and install

## Hardware Setup

Connect your analog joystick:
- X-axis → Analog pin (e.g., A0)
- Y-axis → Analog pin (e.g., A1)
- VCC → 5V or 3.3V
- GND → Ground

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
