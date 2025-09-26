/**
 * @file TomStick.cpp
 * @brief Implementation of TomStick joystick control library
 * @author Tom Dhanabhon
 * @date Jan 14, 2023
 * @version 1.1.0
 */

#include "TomStick.h"

TomStick::TomStick(uint8_t x_pin, uint8_t y_pin)
    : xValue(0), yValue(0), xCenter(DEFAULT_CENTER), yCenter(DEFAULT_CENTER),
      threshold(DEFAULT_THRESHOLD), xPin(x_pin), yPin(y_pin) {
}

void TomStick::begin() {
    pinMode(xPin, INPUT);
    pinMode(yPin, INPUT);

    // Initialize joystick info structure
    joystickInfo.AxisX = 0;
    joystickInfo.AxisY = 0;
    joystickInfo.DeadZoneThreshold = threshold;
}

int TomStick::readRawAxisX() const {
    return analogRead(xPin);
}

int TomStick::readRawAxisY() const {
    return analogRead(yPin);
}

void TomStick::calibrate() {
    long totalX = 0, totalY = 0;

    // Take multiple samples with proper timing
    for (int i = 0; i < CALIBRATION_SAMPLES; i++) {
        totalX += analogRead(xPin);
        totalY += analogRead(yPin);

        // Add delay between samples (except for last sample)
        if (i < CALIBRATION_SAMPLES - 1) {
            delay(CALIBRATION_DELAY);
        }
    }

    // Calculate average center position
    xCenter = totalX / CALIBRATION_SAMPLES;
    yCenter = totalY / CALIBRATION_SAMPLES;
}

void TomStick::setDeadZoneThreshold(int newThreshold) {
    // Validate and constrain threshold value
    newThreshold = abs(newThreshold);

    if (newThreshold > MAX_THRESHOLD) {
        newThreshold = MAX_THRESHOLD;
    }

    threshold = newThreshold;
    joystickInfo.DeadZoneThreshold = threshold;
}

TomStick::Direction TomStick::onMove() {
    // Read current analog values
    xValue = readRawAxisX();
    yValue = readRawAxisY();

    // Apply calibration offset
    xValue -= xCenter;
    yValue -= yCenter;

    // Update joystick info structure
    joystickInfo.AxisX = xValue;
    joystickInfo.AxisY = yValue;

    // Check if movement is within dead zone
    if (abs(xValue) <= threshold && abs(yValue) <= threshold) {
        return CENTER;
    }

    // Determine direction based on axis values
    // Check diagonal directions first for better accuracy
    if (xValue > threshold && yValue > threshold) {
        return DOWN_RIGHT;
    } else if (xValue > threshold && yValue < -threshold) {
        return UP_RIGHT;
    } else if (xValue < -threshold && yValue > threshold) {
        return DOWN_LEFT;
    } else if (xValue < -threshold && yValue < -threshold) {
        return UP_LEFT;
    }
    // Check primary directions
    else if (xValue > threshold) {
        return RIGHT;
    } else if (xValue < -threshold) {
        return LEFT;
    } else if (yValue > threshold) {
        return DOWN;
    } else if (yValue < -threshold) {
        return UP;
    }

    // Fallback (should not reach here with proper logic)
    return UNKNOWN;
}