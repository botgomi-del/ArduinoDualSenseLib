/*
 * DualSenseEdge.h
 * 
 * Header file for DualSense Edge controller library
 * Supports Arduino Mega 2560 with USB Host Shield 2.0
 * 
 * Author: botgomi-del
 * Date: August 2026
 */

#ifndef DUALSENSEEDGE_H
#define DUALSENSEEDGE_H

#include <Arduino.h>
#include <usbhub.h>

// USB VID and PID for DualSense Edge
#define DUALSENSE_EDGE_VID 0x054C
#define DUALSENSE_EDGE_PID 0x0DF2
#define DUALSENSE_EDGE_PID_DONGLE 0x0DF2  // Also used for dongle mode

// Button definitions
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

// D-Pad directions
#define DPAD_UP         0x00
#define DPAD_UP_RIGHT   0x01
#define DPAD_RIGHT      0x02
#define DPAD_DOWN_RIGHT 0x03
#define DPAD_DOWN       0x04
#define DPAD_DOWN_LEFT  0x05
#define DPAD_LEFT       0x06
#define DPAD_UP_LEFT    0x07
#define DPAD_NEUTRAL    0x08

// Report sizes
#define DUALSENSE_REPORT_LENGTH 78
#define DUALSENSE_OUTPUT_REPORT_LENGTH 48

// Report IDs
#define DUALSENSE_INPUT_REPORT_ID 0x01
#define DUALSENSE_OUTPUT_REPORT_ID 0x05

// Touchpad constants
#define TOUCHPAD_WIDTH 1920
#define TOUCHPAD_HEIGHT 1080
#define TOUCHPAD_DATA_OFFSET 33
#define TOUCHPAD_POINTS_COUNT 2

// Report data structure for input
struct DualSenseReport {
  uint8_t reportID;
  uint8_t leftStickX;        // 0-255
  uint8_t leftStickY;        // 0-255
  uint8_t rightStickX;       // 0-255
  uint8_t rightStickY;       // 0-255
  uint8_t l2;                // 0-255
  uint8_t r2;                // 0-255
  uint16_t buttons;          // Button bits
  uint8_t dpad;              // D-Pad (4 bits)
  uint8_t reserved1[5];
  int16_t accelX;            // Accelerometer X
  int16_t accelY;            // Accelerometer Y
  int16_t accelZ;            // Accelerometer Z
  int16_t gyroX;             // Gyroscope X
  int16_t gyroY;             // Gyroscope Y
  int16_t gyroZ;             // Gyroscope Z
  uint8_t reserved2[11];
  uint8_t batteryLevel;      // Battery 0-255 (maps to 0-100%)
  uint8_t reserved3[7];
  uint8_t touchpadData[20];  // Touchpad data
  uint8_t reserved4[21];
};

class DualSenseEdge {
private:
  USB *usb;
  uint8_t addr;
  uint32_t poll;
  
  DualSenseReport currentReport;
  DualSenseReport previousReport;
  
  bool connected;
  
  // Helper functions
  void parseReport(uint8_t *data);
  int16_t convertAnalogTwosComplement(uint16_t value);
  
public:
  DualSenseEdge(USB *usb = NULL);
  
  // Initialization and connection
  bool begin();
  bool isConnected();
  void update();
  
  // Button input methods
  bool getButton(uint16_t button);
  bool getButtonPress(uint16_t button);
  bool getButtonRelease(uint16_t button);
  
  // Analog stick methods
  int getLeftStickX();
  int getLeftStickY();
  int getRightStickX();
  int getRightStickY();
  
  // Trigger methods
  uint8_t getL2Trigger();
  uint8_t getR2Trigger();
  
  // D-Pad methods
  uint8_t getDPad();
  bool isDPadPressed(uint8_t direction);
  
  // Touchpad methods
  bool getTouchpadClick();
  int getTouchpadX(uint8_t touch = 0);
  int getTouchpadY(uint8_t touch = 0);
  
  // IMU sensor methods
  int getAccelX();
  int getAccelY();
  int getAccelZ();
  int getGyroX();
  int getGyroY();
  int getGyroZ();
  
  // Battery and system info
  uint8_t getBatteryLevel();
  bool isCharging();
  
  // Debug methods
  void printDebugInfo();
};

#endif // DUALSENSEEDGE_H