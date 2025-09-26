/**
 * @file BasicControl.ino
 * @brief Example demonstrating basic axis value reading with TomStick library
 * @author Tom Dhanabhon
 *
 * This example shows how to:
 * - Initialize and calibrate the joystick
 * - Set custom dead zone threshold
 * - Read calibrated axis values
 */

#include <TomStick.h>

// Pin definitions
#define JOYSTICK_X_PIN          A0
#define JOYSTICK_Y_PIN          A1

// Create joystick instance
TomStick joystick(JOYSTICK_X_PIN, JOYSTICK_Y_PIN);

void setup() {
    Serial.begin(115200);
    Serial.println("TomStick Basic Control Example");
    Serial.println("==============================\n");

    // Initialize joystick
    joystick.begin();

    Serial.println("Calibrating joystick...");
    Serial.println("Please keep joystick in center position.");
    delay(2000);  // Give user time to center joystick

    // Calibrate center position
    joystick.calibrate();

    // Set custom dead zone threshold (0-512, default: 50)
    joystick.setDeadZoneThreshold(60);

    Serial.print("Calibration complete. Center: X=");
    Serial.print(joystick.getCenterX());
    Serial.print(", Y=");
    Serial.println(joystick.getCenterY());
    Serial.print("Dead zone threshold: ");
    Serial.println(joystick.getDeadZoneThreshold());
    Serial.println("\nAxis values (calibrated):");
    Serial.println("Format: X: value, Y: value\n");
}

void loop() {
    // Update joystick readings
    joystick.onMove();

    // Print calibrated axis values
    Serial.print("X: ");
    Serial.print(joystick.joystickInfo.AxisX);
    Serial.print(", Y: ");
    Serial.print(joystick.joystickInfo.AxisY);

    // Also show raw values for comparison
    Serial.print(" | Raw - X: ");
    Serial.print(joystick.readRawAxisX());
    Serial.print(", Y: ");
    Serial.println(joystick.readRawAxisY());

    delay(100);  // Reasonable delay for serial output
}