/**
 * @file AdvancedControl.ino
 * @brief Advanced example demonstrating all TomStick library features
 * @author Tom Dhanabhon
 *
 * This example demonstrates:
 * - Dynamic dead zone adjustment
 * - Direction change detection
 * - Performance monitoring
 * - Error handling
 */

#include <TomStick.h>

// Pin definitions
#define JOYSTICK_X_PIN          A0
#define JOYSTICK_Y_PIN          A1
#define BUTTON_PIN              2   // Optional button for recalibration

// Create joystick instance
TomStick joystick(JOYSTICK_X_PIN, JOYSTICK_Y_PIN);

// State variables
TomStick::Direction currentDirection = TomStick::UNKNOWN;
TomStick::Direction lastDirection = TomStick::UNKNOWN;
unsigned long lastDirectionChange = 0;
unsigned long directionCount = 0;
bool buttonPressed = false;

void setup() {
    Serial.begin(115200);
    Serial.println("TomStick Advanced Control Example");
    Serial.println("=================================\n");

    // Setup button pin (optional)
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // Initialize joystick
    joystick.begin();

    Serial.println("Performing initial calibration...");
    performCalibration();

    Serial.println("\nAdvanced features:");
    Serial.println("- Press button (pin 2) to recalibrate");
    Serial.println("- Send 't' followed by number to adjust threshold");
    Serial.println("- Send 's' to show statistics");
    Serial.println("\nMove joystick to see advanced output:\n");
}

void loop() {
    // Check for button press (recalibration)
    checkButton();

    // Process serial commands
    processSerialCommands();

    // Update joystick and detect direction changes
    updateJoystick();

    delay(25);  // Fast response time
}

void performCalibration() {
    Serial.println("Keep joystick centered during calibration...");
    delay(1500);

    joystick.calibrate();

    Serial.print("Calibration complete - Center: X=");
    Serial.print(joystick.getCenterX());
    Serial.print(", Y=");
    Serial.print(joystick.getCenterY());
    Serial.print(", Threshold=");
    Serial.println(joystick.getDeadZoneThreshold());
}

void checkButton() {
    bool currentButtonState = !digitalRead(BUTTON_PIN);  // Inverted due to pullup

    if (currentButtonState && !buttonPressed) {
        Serial.println("\n--- Recalibrating joystick ---");
        performCalibration();
        Serial.println("--- Calibration complete ---\n");
    }

    buttonPressed = currentButtonState;
}

void processSerialCommands() {
    if (Serial.available()) {
        char command = Serial.read();

        switch (command) {
            case 't':
            case 'T':
                // Adjust threshold
                if (Serial.available()) {
                    int newThreshold = Serial.parseInt();
                    joystick.setDeadZoneThreshold(newThreshold);
                    Serial.print("Threshold updated to: ");
                    Serial.println(joystick.getDeadZoneThreshold());
                }
                break;

            case 's':
            case 'S':
                // Show statistics
                showStatistics();
                break;

            default:
                Serial.println("Commands: 't<number>' (threshold), 's' (stats)");
                break;
        }

        // Clear remaining characters
        while (Serial.available()) Serial.read();
    }
}

void updateJoystick() {
    lastDirection = currentDirection;
    currentDirection = joystick.onMove();

    // Detect direction changes
    if (currentDirection != lastDirection) {
        unsigned long now = millis();
        unsigned long timeSinceLastChange = now - lastDirectionChange;

        directionCount++;
        lastDirectionChange = now;

        // Print direction with timing info
        Serial.print("[");
        Serial.print(directionCount);
        Serial.print("] ");
        printDirection(currentDirection);

        if (directionCount > 1) {
            Serial.print(" (");
            Serial.print(timeSinceLastChange);
            Serial.print("ms since last change)");
        }

        // Show axis values for non-center positions
        if (currentDirection != TomStick::CENTER) {
            Serial.print(" - X:");
            Serial.print(joystick.joystickInfo.AxisX);
            Serial.print(", Y:");
            Serial.print(joystick.joystickInfo.AxisY);
        }

        Serial.println();
    }
}

void printDirection(TomStick::Direction direction) {
    switch (direction) {
        case TomStick::CENTER:      Serial.print("CENTER"); break;
        case TomStick::UP:          Serial.print("UP"); break;
        case TomStick::DOWN:        Serial.print("DOWN"); break;
        case TomStick::LEFT:        Serial.print("LEFT"); break;
        case TomStick::RIGHT:       Serial.print("RIGHT"); break;
        case TomStick::UP_LEFT:     Serial.print("UP-LEFT"); break;
        case TomStick::UP_RIGHT:    Serial.print("UP-RIGHT"); break;
        case TomStick::DOWN_LEFT:   Serial.print("DOWN-LEFT"); break;
        case TomStick::DOWN_RIGHT:  Serial.print("DOWN-RIGHT"); break;
        default:                    Serial.print("UNKNOWN"); break;
    }
}

void showStatistics() {
    Serial.println("\n=== Joystick Statistics ===");
    Serial.print("Total direction changes: ");
    Serial.println(directionCount);
    Serial.print("Current direction: ");
    printDirection(currentDirection);
    Serial.println();
    Serial.print("Center position: X=");
    Serial.print(joystick.getCenterX());
    Serial.print(", Y=");
    Serial.println(joystick.getCenterY());
    Serial.print("Current position: X=");
    Serial.print(joystick.joystickInfo.AxisX);
    Serial.print(", Y=");
    Serial.println(joystick.joystickInfo.AxisY);
    Serial.print("Dead zone threshold: ");
    Serial.println(joystick.getDeadZoneThreshold());
    Serial.print("Raw readings: X=");
    Serial.print(joystick.readRawAxisX());
    Serial.print(", Y=");
    Serial.println(joystick.readRawAxisY());
    Serial.println("===========================\n");
}