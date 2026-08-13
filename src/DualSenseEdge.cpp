/*
 * DualSenseEdge.cpp
 * 
 * Implementation for DualSense Edge controller library
 * 
 * Author: botgomi-del
 * Date: August 2026
 */

#include "DualSenseEdge.h"

// Constructor
DualSenseEdge::DualSenseEdge(USB *usb) : usb(usb), addr(0), poll(0), connected(false) {
  if (usb == NULL) {
    // Will be initialized in begin()
  }
  memset(&currentReport, 0, sizeof(DualSenseReport));
  memset(&previousReport, 0, sizeof(DualSenseReport));
}

// Initialize USB communication
bool DualSenseEdge::begin() {
  if (usb == NULL) {
    return false;
  }
  
  if (usb->Init() == -1) {
    Serial.println(F("USB Init failed"));
    return false;
  }
  
  Serial.println(F("USB initialized"));
  return true;
}

// Check if controller is connected
bool DualSenseEdge::isConnected() {
  return connected;
}

// Update controller state (call this in loop)
void DualSenseEdge::update() {
  if (usb == NULL) {
    return;
  }
  
  usb->Task();
  
  // Copy current to previous for press/release detection
  memcpy(&previousReport, &currentReport, sizeof(DualSenseReport));
}

// Parse incoming HID report
void DualSenseEdge::parseReport(uint8_t *data) {
  if (data == NULL) {
    return;
  }
  
  // Copy raw data to report structure
  memcpy(&currentReport, data, sizeof(DualSenseReport));
  
  if (!connected) {
    connected = true;
    Serial.println(F("DualSense Edge connected"));
  }
}

// Convert 16-bit value to signed value for analog sticks
int16_t DualSenseEdge::convertAnalogTwosComplement(uint16_t value) {
  // Convert 0-255 to -32768 to 32767
  int16_t centered = (int16_t)value - 128;
  return centered * 256;
}

// Button input methods
bool DualSenseEdge::getButton(uint16_t button) {
  return (currentReport.buttons & button) != 0;
}

bool DualSenseEdge::getButtonPress(uint16_t button) {
  return ((currentReport.buttons & button) != 0) && ((previousReport.buttons & button) == 0);
}

bool DualSenseEdge::getButtonRelease(uint16_t button) {
  return ((currentReport.buttons & button) == 0) && ((previousReport.buttons & button) != 0);
}

// Analog stick methods
int DualSenseEdge::getLeftStickX() {
  return convertAnalogTwosComplement(currentReport.leftStickX);
}

int DualSenseEdge::getLeftStickY() {
  // Invert Y axis (0 = up, 255 = down in raw data)
  return -convertAnalogTwosComplement(currentReport.leftStickY);
}

int DualSenseEdge::getRightStickX() {
  return convertAnalogTwosComplement(currentReport.rightStickX);
}

int DualSenseEdge::getRightStickY() {
  return -convertAnalogTwosComplement(currentReport.rightStickY);
}

// Trigger methods
uint8_t DualSenseEdge::getL2Trigger() {
  return currentReport.l2;
}

uint8_t DualSenseEdge::getR2Trigger() {
  return currentReport.r2;
}

// D-Pad methods
uint8_t DualSenseEdge::getDPad() {
  return currentReport.dpad & 0x0F;
}

bool DualSenseEdge::isDPadPressed(uint8_t direction) {
  uint8_t dpad = getDPad();
  
  switch (direction) {
    case DPAD_UP:
      return (dpad == DPAD_UP || dpad == DPAD_UP_LEFT || dpad == DPAD_UP_RIGHT);
    case DPAD_RIGHT:
      return (dpad == DPAD_RIGHT || dpad == DPAD_UP_RIGHT || dpad == DPAD_DOWN_RIGHT);
    case DPAD_DOWN:
      return (dpad == DPAD_DOWN || dpad == DPAD_DOWN_LEFT || dpad == DPAD_DOWN_RIGHT);
    case DPAD_LEFT:
      return (dpad == DPAD_LEFT || dpad == DPAD_UP_LEFT || dpad == DPAD_DOWN_LEFT);
    default:
      return false;
  }
}

// Touchpad methods
bool DualSenseEdge::getTouchpadClick() {
  return getButton(BTN_TOUCHPAD);
}

int DualSenseEdge::getTouchpadX(uint8_t touch) {
  if (touch >= TOUCHPAD_POINTS_COUNT) {
    return 0;
  }
  uint8_t offset = TOUCHPAD_DATA_OFFSET + (touch * 4);
  uint16_t rawX = (currentReport.touchpadData[offset + 1] << 8) | currentReport.touchpadData[offset];
  return (int)(rawX * 100 / 256);  // Normalize to 0-100
}

int DualSenseEdge::getTouchpadY(uint8_t touch) {
  if (touch >= TOUCHPAD_POINTS_COUNT) {
    return 0;
  }
  uint8_t offset = TOUCHPAD_DATA_OFFSET + (touch * 4);
  uint16_t rawY = (currentReport.touchpadData[offset + 3] << 8) | currentReport.touchpadData[offset + 2];
  return (int)(rawY * 100 / 256);  // Normalize to 0-100
}

// IMU sensor methods
int DualSenseEdge::getAccelX() {
  return currentReport.accelX;
}

int DualSenseEdge::getAccelY() {
  return currentReport.accelY;
}

int DualSenseEdge::getAccelZ() {
  return currentReport.accelZ;
}

int DualSenseEdge::getGyroX() {
  return currentReport.gyroX;
}

int DualSenseEdge::getGyroY() {
  return currentReport.gyroY;
}

int DualSenseEdge::getGyroZ() {
  return currentReport.gyroZ;
}

// Battery and system info
uint8_t DualSenseEdge::getBatteryLevel() {
  // Convert 0-255 to 0-100%
  return (currentReport.batteryLevel * 100) / 255;
}

bool DualSenseEdge::isCharging() {
  // Check charging status bit (usually in reserved area)
  // This may need adjustment based on actual report format
  return false;  // Placeholder
}

// Debug output
void DualSenseEdge::printDebugInfo() {
  Serial.print(F("Connected: "));
  Serial.println(connected);
  Serial.print(F("Battery: "));
  Serial.print(getBatteryLevel());
  Serial.println(F("%"));
  Serial.print(F("Left Stick: "));
  Serial.print(getLeftStickX());
  Serial.print(F(", "));
  Serial.println(getLeftStickY());
  Serial.print(F("Right Stick: "));
  Serial.print(getRightStickX());
  Serial.print(F(", "));
  Serial.println(getRightStickY());
  Serial.print(F("L2: "));
  Serial.print(getL2Trigger());
  Serial.print(F(" R2: "));
  Serial.println(getR2Trigger());
}
