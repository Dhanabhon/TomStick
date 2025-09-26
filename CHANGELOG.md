# TomStick Arduino Library Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](http://keepachangelog.com/)
and this project adheres to [Semantic Versioning](http://semver.org/).

## [1.1.0] - 2025-xx-xx

### Added
- **Comprehensive Documentation**: Full Doxygen-style documentation for all classes, methods, and enums
- **New Getter Methods**: Added `getCenterX()`, `getCenterY()`, and `getDeadZoneThreshold()` for state access
- **Advanced Example**: New `AdvancedControl.ino` with dynamic threshold adjustment, statistics, and button controls
- **Const Correctness**: Read-only methods now properly marked as `const`
- **Input Validation**: Enhanced bounds checking and error handling for all parameters
- **Modern C++ Constants**: Added meaningful constants for default values and limits
- **Enhanced Examples**: Improved user feedback, calibration guidance, and error handling

### Changed
- **Modern Types**: Constructor now uses `uint8_t` instead of deprecated `byte` type
- **Breaking**: Removed default parameter from `setDeadZoneThreshold()` for clearer API
- **Header Guards**: Updated from `_____TomStick__` to standard `TOMSTICK_H`
- **Calibration Logic**: Improved timing algorithm for more reliable center detection
- **Direction Detection**: Optimized algorithm with better diagonal direction handling
- **Naming Conventions**: Consistent variable and method naming throughout codebase
- **Memory Efficiency**: Optimized initialization and reduced memory footprint
- **Code Quality**: Enhanced readability and maintainability across all files

### Fixed
- **Calibration Timing**: Resolved timing issues causing inconsistent center position detection
- **Typo Correction**: Fixed "DONW-LEFT" to "DOWN-LEFT" in example output
- **Memory Initialization**: Proper member variable initialization in constructor
- **Function Signatures**: Resolved inconsistencies in method declarations and definitions
- **Direction Logic**: Improved edge case handling in movement detection

## 1.0.1 - May 27, 2023

### Fixed
- Fix the wording of the dead zone function

## 1.0.0 - Apr 27, 2023

### Added
- First stable release
- Basic joystick direction detection
- Dead zone functionality
- Calibration system
- Basic examples

## 0.0.1 - Initial Release

### Added
- Initial library structure
- Core joystick functionality
