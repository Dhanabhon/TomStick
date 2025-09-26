/**
 * @file TomStick.h
 * @brief Arduino library for controlling joystick axes with directional detection
 * @author Tom Dhanabhon
 * @date Jan 14, 2023
 * @version 1.1.0
 */

#ifndef TOMSTICK_H
#define TOMSTICK_H

#include <Arduino.h>

/**
 * @class TomStick
 * @brief Main class for joystick control and directional detection
 */
class TomStick {
    public:
        /**
         * @enum Direction
         * @brief Enumeration of possible joystick directions
         */
        enum Direction {
            UP = 0,          ///< Joystick moved up
            DOWN = 1,        ///< Joystick moved down
            LEFT = 2,        ///< Joystick moved left
            RIGHT = 3,       ///< Joystick moved right
            UP_RIGHT = 4,    ///< Joystick moved up-right diagonal
            UP_LEFT = 5,     ///< Joystick moved up-left diagonal
            DOWN_RIGHT = 6,  ///< Joystick moved down-right diagonal
            DOWN_LEFT = 7,   ///< Joystick moved down-left diagonal
            CENTER = 8,      ///< Joystick in center position (within dead zone)
            UNKNOWN = 9      ///< Unknown or invalid state
        };

        /**
         * @struct JoystickInfo
         * @brief Structure containing current joystick state information
         */
        struct JoystickInfo {
            int AxisX;              ///< Current X-axis value (calibrated)
            int AxisY;              ///< Current Y-axis value (calibrated)
            int DeadZoneThreshold;  ///< Current dead zone threshold
        };
        
        /**
         * @brief Constructor for TomStick object
         * @param x_pin Analog pin for X-axis input
         * @param y_pin Analog pin for Y-axis input
         */
        TomStick(uint8_t x_pin, uint8_t y_pin);

        /**
         * @brief Initialize the joystick (call in setup())
         */
        void begin();

        /**
         * @brief Read raw X-axis analog value (0-1023)
         * @return Raw X-axis value
         */
        int readRawAxisX() const;

        /**
         * @brief Read raw Y-axis analog value (0-1023)
         * @return Raw Y-axis value
         */
        int readRawAxisY() const;

        /**
         * @brief Calibrate joystick center position
         * @note Should be called when joystick is in neutral position
         */
        void calibrate();

        /**
         * @brief Get current joystick direction
         * @return Current direction as Direction enum
         */
        Direction onMove();

        /**
         * @brief Set the dead zone threshold
         * @param threshold Dead zone value (0-512), values closer to center than this are ignored
         */
        void setDeadZoneThreshold(int threshold);

        /**
         * @brief Get current joystick center X position
         * @return X center value
         */
        int getCenterX() const { return xCenter; }

        /**
         * @brief Get current joystick center Y position
         * @return Y center value
         */
        int getCenterY() const { return yCenter; }

        /**
         * @brief Get current dead zone threshold
         * @return Current threshold value
         */
        int getDeadZoneThreshold() const { return threshold; }

        JoystickInfo joystickInfo;  ///< Public access to current joystick information
        
    private:
        // Current axis values (calibrated)
        int xValue;
        int yValue;

        // Center position values (determined by calibration)
        int xCenter;
        int yCenter;

        // Dead zone threshold
        int threshold;

        // Pin assignments
        uint8_t xPin;
        uint8_t yPin;

        // Constants
        static const int DEFAULT_CENTER = 512;     ///< Default center value for 10-bit ADC
        static const int DEFAULT_THRESHOLD = 50;   ///< Default dead zone threshold
        static const int MAX_THRESHOLD = 512;      ///< Maximum allowed threshold
        static const int CALIBRATION_SAMPLES = 10; ///< Number of samples for calibration
        static const unsigned long CALIBRATION_DELAY = 50; ///< Delay between calibration samples (ms)
};

#endif