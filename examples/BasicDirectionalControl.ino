/**
 * @file BasicDirectionalControl.ino
 * @brief Example demonstrating basic directional control with TomStick library
 * @author Tom Dhanabhon
 *
 * This example shows how to:
 * - Initialize the joystick
 * - Calibrate the center position
 * - Read directional movement
 */

#include <TomStick.h>

// Pin definitions
#define JOYSTICK_X_PIN          A0
#define JOYSTICK_Y_PIN          A1

// Create joystick instance
TomStick joystick(JOYSTICK_X_PIN, JOYSTICK_Y_PIN);
TomStick::Direction currentDirection = TomStick::UNKNOWN;

void setup() {
    Serial.begin(115200);
    Serial.println("TomStick Basic Directional Control Example");
    Serial.println("==========================================\n");

    // Initialize joystick
    joystick.begin();

    Serial.println("Calibrating joystick...");
    Serial.println("Please keep joystick in center position.");
    delay(2000);  // Give user time to center joystick

    // Calibrate center position
    joystick.calibrate();

    Serial.print("Calibration complete. Center: X=");
    Serial.print(joystick.getCenterX());
    Serial.print(", Y=");
    Serial.println(joystick.getCenterY());
    Serial.println("\nMove the joystick to see directional output:\n");
}

void loop() {
    TomStick::Direction previousDirection = currentDirection;
    currentDirection = joystick.onMove();

    // Only print when direction changes to avoid spam
    if (currentDirection != previousDirection) {
        switch (currentDirection) {
            case TomStick::CENTER:
                Serial.println("CENTER");
                break;
            case TomStick::UP_LEFT:
                Serial.println("UP-LEFT");
                break;
            case TomStick::UP:
                Serial.println("UP");
                break;
            case TomStick::UP_RIGHT:
                Serial.println("UP-RIGHT");
                break;
            case TomStick::LEFT:
                Serial.println("LEFT");
                break;
            case TomStick::RIGHT:
                Serial.println("RIGHT");
                break;
            case TomStick::DOWN_LEFT:
                Serial.println("DOWN-LEFT");  // Fixed typo: was "DONW-LEFT"
                break;
            case TomStick::DOWN:
                Serial.println("DOWN");
                break;
            case TomStick::DOWN_RIGHT:
                Serial.println("DOWN-RIGHT");
                break;
            default:
                Serial.println("UNKNOWN");
                break;
        }
    }

    delay(50);  // Small delay to avoid overwhelming the serial output
}