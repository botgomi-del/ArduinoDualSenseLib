# ArduinoDualSenseLib

A comprehensive Arduino library for interfacing with the PlayStation DualSense Edge controller via USB Host Shield 2.0 on Arduino Mega 2560.

## Overview

This library enables Arduino Mega 2560 boards equipped with a USB Host Shield to communicate with the DualSense Edge controller. The library prioritizes basic input functionality while maintaining extensibility for advanced features.

## Features

### Current Implementation
- ✅ Button input detection (Cross, Circle, Square, Triangle, L1, L2, R1, R2, etc.)
- ✅ D-Pad input
- ✅ Left and Right analog stick reading
- ✅ Touchpad input
- ✅ IMU sensor data (accelerometer, gyroscope)
- ✅ Battery status reporting

### Future Implementation
- 🔄 Haptic feedback control
- 🔄 Adaptive trigger support
- 🔄 LED RGB control
- 🔄 Additional paddle support

## Hardware Requirements

- Arduino Mega 2560
- USB Host Shield 2.0 (compatible with Mega 2560)
- DualSense Edge Controller
- USB-C cable or wireless connectivity

### Pin Configuration (Arduino Mega 2560)

| Signal | Pin |
|--------|-----|
| SPI SCK | 52 |
| SPI MISO | 50 |
| SPI MOSI | 51 |
| SPI SS | 53 |

## Installation

1. Download or clone this repository:
   ```
   git clone https://github.com/botgomi-del/ArduinoDualSenseLib.git
   ```

2. Copy the `ArduinoDualSenseLib` folder to your Arduino libraries directory:
   - Windows: `Documents/Arduino/libraries/`
   - macOS: `~/Documents/Arduino/libraries/`
   - Linux: `~/Arduino/libraries/`

3. Restart the Arduino IDE

## Quick Start

```cpp
#include <ArduinoDualSenseLib.h>

DualSenseEdge controller;

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  if (!controller.begin()) {
    Serial.println("Failed to initialize DualSense Edge controller");
    while (1); // Halt
  }
  
  Serial.println("DualSense Edge controller connected!");
}

void loop() {
  controller.update();
  
  if (controller.isConnected()) {
    // Read button inputs
    if (controller.getButton(BTN_CROSS)) {
      Serial.println("Cross pressed");
    }
    
    // Read analog sticks
    int leftX = controller.getLeftStickX();
    int leftY = controller.getLeftStickY();
    Serial.print("Left Stick: ");
    Serial.print(leftX);
    Serial.print(", ");
    Serial.println(leftY);
    
    // Read battery level
    Serial.print("Battery: ");
    Serial.print(controller.getBatteryLevel());
    Serial.println("%");
  }
  
  delay(50);
}
```

## API Reference

### Initialization
- `bool begin()` - Initialize the controller and USB communication

### Connection Status
- `bool isConnected()` - Check if controller is connected

### Button Input
- `bool getButton(uint8_t button)` - Read button state
- `bool getButtonPress(uint8_t button)` - Get button press event
- `bool getButtonRelease(uint8_t button)` - Get button release event

### Analog Input
- `int getLeftStickX()` - Read left stick X-axis (-32768 to 32767)
- `int getLeftStickY()` - Read left stick Y-axis (-32768 to 32767)
- `int getRightStickX()` - Read right stick X-axis (-32768 to 32767)
- `int getRightStickY()` - Read right stick Y-axis (-32768 to 32767)

### Triggers
- `int getL2Trigger()` - Read L2 trigger value (0-255)
- `int getR2Trigger()` - Read R2 trigger value (0-255)

### Additional Input
- `bool getDPad(uint8_t direction)` - Read D-pad direction
- `bool getTouchpadClick()` - Read touchpad click
- `int getTouchpadX()` - Read touchpad X position
- `int getTouchpadY()` - Read touchpad Y position

### Sensor Data
- `int getAccelX()` - Read X-axis acceleration
- `int getAccelY()` - Read Y-axis acceleration
- `int getAccelZ()` - Read Z-axis acceleration
- `int getGyroX()` - Read X-axis rotation
- `int getGyroY()` - Read Y-axis rotation
- `int getGyroZ()` - Read Z-axis rotation

### System Information
- `uint8_t getBatteryLevel()` - Get battery level (0-100%)
- `bool isCharging()` - Check if controller is charging

## Button Definitions

```cpp
#define BTN_CROSS       0x01
#define BTN_CIRCLE      0x02
#define BTN_SQUARE      0x04
#define BTN_TRIANGLE    0x08
#define BTN_L1          0x10
#define BTN_L2          0x20
#define BTN_R1          0x40
#define BTN_R2          0x80
#define BTN_L3          0x100
#define BTN_R3          0x200
#define BTN_OPTIONS     0x400
#define BTN_CREATE      0x800
#define BTN_PS          0x1000
#define BTN_TOUCHPAD    0x2000
```

## D-Pad Directions

```cpp
#define DPAD_UP         0x01
#define DPAD_RIGHT      0x02
#define DPAD_DOWN       0x04
#define DPAD_LEFT       0x08
```

## Examples

See the `examples/` folder for detailed usage examples:
- `BasicInput.ino` - Basic button and stick reading
- `AnalogInput.ino` - Detailed analog input handling
- `IMUData.ino` - Accelerometer and gyroscope reading
- `BatteryMonitor.ino` - Battery level monitoring

## Troubleshooting

### Controller not recognized
- Verify USB Host Shield is properly installed
- Check SPI pin connections on Mega 2560
- Ensure DualSense Edge is in pairing mode
- Update USB Host Shield 2.0 library to latest version

### Unstable connection
- Add delays between USB.Task() calls
- Check USB cable quality
- Verify power supply is adequate
- Reduce Serial baud rate if communication issues occur

### Input values incorrect
- Calibrate analog sticks (see examples)
- Check for electromagnetic interference
- Verify firmware version of DualSense Edge

## Dependencies

- [USB Host Shield Library 2.0](https://github.com/felis/USB_Host_Shield_2.0) - Core USB communication

## License

MIT License - See LICENSE file for details

## Contributing

Contributions are welcome! Please feel free to submit issues, feature requests, or pull requests.

## References

- [USB Host Shield 2.0 GitHub](https://github.com/felis/USB_Host_Shield_2.0)
- [DualSense Controller Protocol Documentation](https://github.com/chaifix/PS5-esp32)
- [Arduino Mega 2560 Pinout](https://www.arduino.cc/en/uploads/Main/ArduinoMega2560_R3-01-Schematic.pdf)

## Support

For issues and questions:
- Open an issue on [GitHub Issues](https://github.com/botgomi-del/ArduinoDualSenseLib/issues)
- Check existing documentation and examples

---

**Author:** botgomi-del  
**Last Updated:** August 2026