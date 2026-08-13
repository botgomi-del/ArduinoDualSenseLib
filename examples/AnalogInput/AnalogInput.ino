/*
 * AnalogInput.ino
 * 
 * Detailed example for reading and processing analog input from DualSense Edge
 * Includes stick calibration and deadzone handling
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

// Deadzone values - adjust based on your controller's sensitivity
const int STICK_DEADZONE = 5000;      // Deadzone for analog sticks
const int TRIGGER_DEADZONE = 10;      // Deadzone for triggers

// For displaying analog values in a graphical representation
const int DISPLAY_WIDTH = 20;

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println();
  Serial.println(F("======================================"));
  Serial.println(F("DualSense Edge - Analog Input Example"));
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
  
  if (controller.isConnected()) {
    // === READ ANALOG STICK VALUES ===
    int leftX = controller.getLeftStickX();
    int leftY = controller.getLeftStickY();
    int rightX = controller.getRightStickX();
    int rightY = controller.getRightStickY();
    
    // === APPLY DEADZONE ===
    leftX = applyDeadzone(leftX, STICK_DEADZONE);
    leftY = applyDeadzone(leftY, STICK_DEADZONE);
    rightX = applyDeadzone(rightX, STICK_DEADZONE);
    rightY = applyDeadzone(rightY, STICK_DEADZONE);
    
    // === DISPLAY LEFT STICK ===
    Serial.print(F("Left Stick:  "));
    Serial.print(F("X="));
    Serial.print(leftX, DEC);
    Serial.print(F(" "));
    drawBar(leftX);
    Serial.print(F(" |"));
    Serial.println();
    
    Serial.print(F("             Y="));
    Serial.print(leftY, DEC);
    Serial.print(F(" "));
    drawBar(leftY);
    Serial.print(F(" |"));
    Serial.println();
    
    // === DISPLAY RIGHT STICK ===
    Serial.print(F("Right Stick: "));
    Serial.print(F("X="));
    Serial.print(rightX, DEC);
    Serial.print(F(" "));
    drawBar(rightX);
    Serial.print(F(" |"));
    Serial.println();
    
    Serial.print(F("             Y="));
    Serial.print(rightY, DEC);
    Serial.print(F(" "));
    drawBar(rightY);
    Serial.print(F(" |"));
    Serial.println();
    
    // === READ TRIGGER VALUES ===
    uint8_t l2 = controller.getL2Trigger();
    uint8_t r2 = controller.getR2Trigger();
    
    // Apply deadzone to triggers
    if (l2 < TRIGGER_DEADZONE) l2 = 0;
    if (r2 < TRIGGER_DEADZONE) r2 = 0;
    
    // === DISPLAY TRIGGERS ===
    Serial.print(F("L2 Trigger: "));
    Serial.print(l2);
    Serial.print(F(" [")); 
    for (int i = 0; i < (l2 / 16); i++) Serial.print(F("="));
    Serial.println(F("]"));
    
    Serial.print(F("R2 Trigger: "));
    Serial.print(r2);
    Serial.print(F(" [")); 
    for (int i = 0; i < (r2 / 16); i++) Serial.print(F("="));
    Serial.println(F("]"));
    
    // === CALCULATE STICK MAGNITUDE AND ANGLE ===
    float leftMagnitude = sqrt((leftX * leftX) + (leftY * leftY));
    float rightMagnitude = sqrt((rightX * rightX) + (rightY * rightY));
    
    float leftAngle = atan2(leftY, leftX) * 180 / PI;
    float rightAngle = atan2(rightY, rightX) * 180 / PI;
    
    Serial.print(F("Left Stick Magnitude: "));
    Serial.print(leftMagnitude, 0);
    Serial.print(F(" Angle: "));
    Serial.print(leftAngle, 1);
    Serial.println(F(" degrees"));
    
    Serial.print(F("Right Stick Magnitude: "));
    Serial.print(rightMagnitude, 0);
    Serial.print(F(" Angle: "));
    Serial.print(rightAngle, 1);
    Serial.println(F(" degrees"));
    
    // === SEPARATOR ===
    Serial.println(F("-----------------------------------"));
    
  } else {
    Serial.println(F("Waiting for controller..."));
  }
  
  delay(500);  // Update every 500ms
}

/*
 * Apply deadzone to analog input value
 * Values within deadzone are set to 0
 * Values outside deadzone are scaled proportionally
 */
int applyDeadzone(int value, int deadzone) {
  if (abs(value) < deadzone) {
    return 0;
  }
  
  // Scale the value: (value - deadzone) / (max - deadzone)
  if (value > 0) {
    return ((value - deadzone) * 32767) / (32767 - deadzone);
  } else {
    return ((value + deadzone) * -32768) / (32768 - deadzone);
  }
}

/*
 * Draw a visual bar representation of analog value
 * Used for graphical display of stick positions
 */
void drawBar(int value) {
  int barPosition = map(value, -32768, 32767, 0, DISPLAY_WIDTH);
  
  Serial.print(F("["));
  for (int i = 0; i < DISPLAY_WIDTH; i++) {
    if (i == DISPLAY_WIDTH / 2) {
      Serial.print(F("|"));  // Center mark
    } else if (i == barPosition) {
      Serial.print(F("*"));  // Current position
    } else {
      Serial.print(F("-"));
    }
  }
  Serial.print(F("]"));
}
