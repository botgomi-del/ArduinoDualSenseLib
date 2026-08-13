/*
 * BasicInput.ino
 * 
 * Basic example demonstrating button and stick input from DualSense Edge controller
 * This is the simplest example to get started with the library
 * 
 * Required:
 * - Arduino Mega 2560
 * - USB Host Shield 2.0
 * - DualSenseEdge library installed
 * - USB Host Shield Library 2.0 installed
 */

#include <usbhub.h>
#include <DualSenseEdge.h>

// Create USB object and DualSense Edge controller object
USB Usb;
DualSenseEdge controller(&Usb);

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println();
  Serial.println(F("======================================"));
  Serial.println(F("DualSense Edge - Basic Input Example"));
  Serial.println(F("======================================"));
  Serial.println();
  
  // Initialize the controller
  if (!controller.begin()) {
    Serial.println(F("Failed to initialize USB Host Shield"));
    Serial.println(F("Please check your connections:"));
    Serial.println(F("  - SCK:  Pin 52"));
    Serial.println(F("  - MISO: Pin 50"));
    Serial.println(F("  - MOSI: Pin 51"));
    Serial.println(F("  - SS:   Pin 53"));
    while (1);  // Halt
  }
  
  Serial.println(F("USB Host Shield initialized successfully!"));
  Serial.println(F("Waiting for DualSense Edge controller..."));
  Serial.println();
}

void loop() {
  // Update controller state - MUST be called in every loop
  controller.update();
  
  // Check if controller is connected
  if (controller.isConnected()) {
    
    // === BUTTON INPUT ===
    // Check individual buttons
    if (controller.getButtonPress(BTN_CROSS)) {
      Serial.println(F("[BUTTON] Cross pressed"));
    }
    if (controller.getButtonPress(BTN_CIRCLE)) {
      Serial.println(F("[BUTTON] Circle pressed"));
    }
    if (controller.getButtonPress(BTN_SQUARE)) {
      Serial.println(F("[BUTTON] Square pressed"));
    }
    if (controller.getButtonPress(BTN_TRIANGLE)) {
      Serial.println(F("[BUTTON] Triangle pressed"));
    }
    
    // Shoulder buttons
    if (controller.getButtonPress(BTN_L1)) {
      Serial.println(F("[BUTTON] L1 pressed"));
    }
    if (controller.getButtonPress(BTN_R1)) {
      Serial.println(F("[BUTTON] R1 pressed"));
    }
    
    // Menu buttons
    if (controller.getButtonPress(BTN_OPTIONS)) {
      Serial.println(F("[BUTTON] Options pressed"));
    }
    if (controller.getButtonPress(BTN_CREATE)) {
      Serial.println(F("[BUTTON] Create pressed"));
    }
    
    // PS button
    if (controller.getButtonPress(BTN_PS)) {
      Serial.println(F("[BUTTON] PS button pressed"));
    }
    
    // Stick clicks
    if (controller.getButtonPress(BTN_L3)) {
      Serial.println(F("[BUTTON] L3 (Left stick click) pressed"));
    }
    if (controller.getButtonPress(BTN_R3)) {
      Serial.println(F("[BUTTON] R3 (Right stick click) pressed"));
    }
    
    // === ANALOG STICK INPUT ===
    int leftX = controller.getLeftStickX();
    int leftY = controller.getLeftStickY();
    int rightX = controller.getRightStickX();
    int rightY = controller.getRightStickY();
    
    // Only print if stick is moved significantly (deadzone)
    if (abs(leftX) > 5000 || abs(leftY) > 5000) {
      Serial.print(F("[LEFT STICK] X: "));
      Serial.print(leftX);
      Serial.print(F(" Y: "));
      Serial.println(leftY);
    }
    
    if (abs(rightX) > 5000 || abs(rightY) > 5000) {
      Serial.print(F("[RIGHT STICK] X: "));
      Serial.print(rightX);
      Serial.print(F(" Y: "));
      Serial.println(rightY);
    }
    
    // === TRIGGER INPUT ===
    uint8_t l2 = controller.getL2Trigger();
    uint8_t r2 = controller.getR2Trigger();
    
    if (l2 > 10) {
      Serial.print(F("[L2 TRIGGER] "));
      Serial.println(l2);
    }
    if (r2 > 10) {
      Serial.print(F("[R2 TRIGGER] "));
      Serial.println(r2);
    }
    
    // === D-PAD INPUT ===
    if (controller.isDPadPressed(DPAD_UP)) {
      Serial.println(F("[D-PAD] Up pressed"));
    }
    if (controller.isDPadPressed(DPAD_DOWN)) {
      Serial.println(F("[D-PAD] Down pressed"));
    }
    if (controller.isDPadPressed(DPAD_LEFT)) {
      Serial.println(F("[D-PAD] Left pressed"));
    }
    if (controller.isDPadPressed(DPAD_RIGHT)) {
      Serial.println(F("[D-PAD] Right pressed"));
    }
    
    // === BATTERY INFORMATION ===
    static unsigned long lastBatteryPrint = 0;
    if (millis() - lastBatteryPrint > 5000) {  // Print every 5 seconds
      Serial.print(F("[BATTERY] Level: "));
      Serial.print(controller.getBatteryLevel());
      Serial.println(F("%"));
      lastBatteryPrint = millis();
    }
    
  } else {
    // Controller not connected - show status periodically
    static unsigned long lastStatusPrint = 0;
    if (millis() - lastStatusPrint > 1000) {
      Serial.println(F("[STATUS] Waiting for controller connection..."));
      lastStatusPrint = millis();
    }
  }
  
  // Small delay to prevent serial spam
  delay(10);
}
