/*
 * IMUData.ino
 * 
 * Example demonstrating IMU sensor data from DualSense Edge controller
 * Reads accelerometer and gyroscope data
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

// IMU calibration values - these may need adjustment based on your specific controller
const float ACCEL_SCALE = 8192.0;     // Sensitivity for ±8g range
const float GYRO_SCALE = 1024.0;      // Sensitivity for ±2000°/s range

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println();
  Serial.println(F("======================================"));
  Serial.println(F("DualSense Edge - IMU Data Example"));
  Serial.println(F("======================================"));
  Serial.println();
  
  if (!controller.begin()) {
    Serial.println(F("Failed to initialize USB Host Shield"));
    while (1);
  }
  
  Serial.println(F("USB Host Shield initialized!"));
  Serial.println(F("Waiting for DualSense Edge controller..."));
  Serial.println();
  Serial.println(F("Place controller on a flat surface for 3 seconds to calibrate..."));
  delay(3000);
  Serial.println(F("Calibration complete!"));
  Serial.println();
}

void loop() {
  controller.update();
  
  if (controller.isConnected()) {
    
    // === READ RAW IMU DATA ===
    int16_t accelX_raw = controller.getAccelX();
    int16_t accelY_raw = controller.getAccelY();
    int16_t accelZ_raw = controller.getAccelZ();
    
    int16_t gyroX_raw = controller.getGyroX();
    int16_t gyroY_raw = controller.getGyroY();
    int16_t gyroZ_raw = controller.getGyroZ();
    
    // === CONVERT TO HUMAN-READABLE VALUES ===
    // Accelerometer: convert to g (gravitational units)
    float accelX = accelX_raw / ACCEL_SCALE;
    float accelY = accelY_raw / ACCEL_SCALE;
    float accelZ = accelZ_raw / ACCEL_SCALE;
    
    // Gyroscope: convert to degrees per second
    float gyroX = gyroX_raw / GYRO_SCALE;
    float gyroY = gyroY_raw / GYRO_SCALE;
    float gyroZ = gyroZ_raw / GYRO_SCALE;
    
    // === DISPLAY ACCELEROMETER DATA ===
    Serial.println(F("=== ACCELEROMETER ==="));
    Serial.print(F("X: "));
    Serial.print(accelX, 3);
    Serial.print(F(" g (raw: "));
    Serial.print(accelX_raw);
    Serial.println(F(")"));
    
    Serial.print(F("Y: "));
    Serial.print(accelY, 3);
    Serial.print(F(" g (raw: "));
    Serial.print(accelY_raw);
    Serial.println(F(")"));
    
    Serial.print(F("Z: "));
    Serial.print(accelZ, 3);
    Serial.print(F(" g (raw: "));
    Serial.print(accelZ_raw);
    Serial.println(F(")"));
    
    // === CALCULATE ACCELERATION MAGNITUDE ===
    float accelMagnitude = sqrt((accelX * accelX) + (accelY * accelY) + (accelZ * accelZ));
    Serial.print(F("Magnitude: "));
    Serial.print(accelMagnitude, 3);
    Serial.println(F(" g"));
    
    // === DISPLAY GYROSCOPE DATA ===
    Serial.println(F("=== GYROSCOPE ==="));
    Serial.print(F("X: "));
    Serial.print(gyroX, 2);
    Serial.print(F(" °/s (raw: "));
    Serial.print(gyroX_raw);
    Serial.println(F(")"));
    
    Serial.print(F("Y: "));
    Serial.print(gyroY, 2);
    Serial.print(F(" °/s (raw: "));
    Serial.print(gyroY_raw);
    Serial.println(F(")"));
    
    Serial.print(F("Z: "));
    Serial.print(gyroZ, 2);
    Serial.print(F(" °/s (raw: "));
    Serial.print(gyroZ_raw);
    Serial.println(F(")"));
    
    // === CALCULATE ANGULAR VELOCITY MAGNITUDE ===
    float gyroMagnitude = sqrt((gyroX * gyroX) + (gyroY * gyroY) + (gyroZ * gyroZ));
    Serial.print(F("Angular Velocity: "));
    Serial.print(gyroMagnitude, 2);
    Serial.println(F(" °/s"));
    
    // === MOTION DETECTION ===
    Serial.println(F("=== MOTION STATUS ==="));
    if (accelMagnitude > 1.2) {
      Serial.println(F("[MOTION] Significant acceleration detected!"));
    }
    if (gyroMagnitude > 100) {
      Serial.println(F("[MOTION] Rapid rotation detected!"));
    }
    
    // === ORIENTATION ESTIMATION (using accelerometer) ===
    float pitch = atan2(accelY, accelZ) * 180 / PI;
    float roll = atan2(accelX, accelZ) * 180 / PI;
    Serial.print(F("Estimated Pitch: "));
    Serial.print(pitch, 1);
    Serial.print(F(" degrees, Roll: "));
    Serial.print(roll, 1);
    Serial.println(F(" degrees"));
    
    // === SEPARATOR ===
    Serial.println(F("-----------------------------------"));
    
  } else {
    Serial.println(F("Waiting for controller..."));
  }
  
  delay(500);  // Update every 500ms
}
