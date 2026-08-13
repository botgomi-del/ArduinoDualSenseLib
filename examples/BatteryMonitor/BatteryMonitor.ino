/*
 * BatteryMonitor.ino
 * 
 * Example for monitoring DualSense Edge controller battery level
 * Provides alerts when battery is low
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

// Battery level thresholds
const uint8_t BATTERY_CRITICAL = 10;   // Red alert below 10%
const uint8_t BATTERY_LOW = 25;        // Yellow alert below 25%
const uint8_t BATTERY_GOOD = 75;       // Green above 75%

// Timing variables
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 1000;  // Update every 1 second

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println();
  Serial.println(F("======================================"));
  Serial.println(F("DualSense Edge - Battery Monitor"));
  Serial.println(F("======================================"));
  Serial.println();
  
  if (!controller.begin()) {
    Serial.println(F("Failed to initialize USB Host Shield"));
    while (1);
  }
  
  Serial.println(F("USB Host Shield initialized!"));
  Serial.println(F("Waiting for DualSense Edge controller..."));
  Serial.println();
}

void loop() {
  controller.update();
  
  // Update battery status periodically
  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();
    
    if (controller.isConnected()) {
      uint8_t batteryLevel = controller.getBatteryLevel();
      bool isCharging = controller.isCharging();
      
      // === DISPLAY BATTERY LEVEL ===
      Serial.print(F("[BATTERY] Level: "));
      Serial.print(batteryLevel);
      Serial.print(F("%"));
      
      // === CHARGING STATUS ===
      if (isCharging) {
        Serial.print(F(" [CHARGING]"));
      }
      Serial.println();
      
      // === VISUAL BAR ===
      Serial.print(F("[BAR] ["));
      int barLength = batteryLevel / 5;  // 20 characters = 100%
      for (int i = 0; i < 20; i++) {
        if (i < barLength) {
          Serial.print(F("="));
        } else {
          Serial.print(F("-"));
        }
      }
      Serial.println(F("]"));
      
      // === STATUS BASED ON LEVEL ===
      Serial.print(F("[STATUS] "));
      if (batteryLevel >= BATTERY_GOOD) {
        Serial.println(F("Battery OK ✓"));
      } else if (batteryLevel >= BATTERY_LOW) {
        Serial.println(F("Battery LOW ⚠"));
      } else if (batteryLevel > BATTERY_CRITICAL) {
        Serial.println(F("Battery CRITICAL ⚠⚠ - Please charge soon!"));
      } else {
        Serial.println(F("Battery EMPTY ✗✗ - Charge immediately!"));
      }
      
      // === ESTIMATED TIME REMAINING (rough estimate) ===
      float estimatedHours = (batteryLevel / 100.0) * 10.0;  // Assuming 10 hour battery
      Serial.print(F("[ESTIMATE] Approximately "));
      Serial.print(estimatedHours, 1);
      Serial.println(F(" hours remaining"));
      
      Serial.println();
      
    } else {
      Serial.println(F("[STATUS] Waiting for controller connection..."));
    }
  }
  
  delay(100);
}
