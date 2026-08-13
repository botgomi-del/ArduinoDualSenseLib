/*
 * ControllerStatus.ino
 * 
 * Comprehensive example showing complete controller status and debug information
 * Useful for troubleshooting and understanding controller behavior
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

// Menu state
enum MenuState {
  MENU_MAIN,
  MENU_BUTTONS,
  MENU_STICKS,
  MENU_TRIGGERS,
  MENU_IMU,
  MENU_BATTERY
};

MenuState currentMenu = MENU_MAIN;
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 500;  // Update every 500ms

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  Serial.println();
  Serial.println(F("======================================"));
  Serial.println(F("DualSense Edge - Controller Status"));
  Serial.println(F("======================================"));
  Serial.println();
  
  if (!controller.begin()) {
    Serial.println(F("Failed to initialize USB Host Shield"));
    Serial.println(F("Connection check:"));
    Serial.println(F("  1. Ensure USB Host Shield is properly installed"));
    Serial.println(F("  2. Check SPI pin connections on Mega 2560"));
    Serial.println(F("  3. Verify USB Host Shield Library 2.0 is installed"));
    while (1);
  }
  
  Serial.println(F("USB Host Shield initialized!"));
  Serial.println(F("Waiting for DualSense Edge controller..."));
  Serial.println();
  
  printMenu();
}

void loop() {
  controller.update();
  
  // Check for serial input (menu navigation)
  if (Serial.available()) {
    char input = Serial.read();
    handleMenuInput(input);
  }
  
  // Update display periodically
  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();
    
    if (controller.isConnected()) {
      displayCurrentMenu();
    } else {
      Serial.println(F("[STATUS] Waiting for controller connection..."));
    }
  }
  
  delay(100);
}

void handleMenuInput(char input) {
  switch (input) {
    case '1':
      currentMenu = MENU_MAIN;
      printMenu();
      break;
    case '2':
      currentMenu = MENU_BUTTONS;
      Serial.println(F("Buttons Menu"));
      break;
    case '3':
      currentMenu = MENU_STICKS;
      Serial.println(F("Analog Sticks Menu"));
      break;
    case '4':
      currentMenu = MENU_TRIGGERS;
      Serial.println(F("Triggers Menu"));
      break;
    case '5':
      currentMenu = MENU_IMU;
      Serial.println(F("IMU Sensor Menu"));
      break;
    case '6':
      currentMenu = MENU_BATTERY;
      Serial.println(F("Battery Status Menu"));
      break;
    default:
      break;
  }
}

void printMenu() {
  Serial.println();
  Serial.println(F("========== MAIN MENU =========="));
  Serial.println(F("Select an option:"));
  Serial.println(F("  1 - Main Menu"));
  Serial.println(F("  2 - Button Status"));
  Serial.println(F("  3 - Analog Sticks"));
  Serial.println(F("  4 - Triggers"));
  Serial.println(F("  5 - IMU Sensors"));
  Serial.println(F("  6 - Battery Status"));
  Serial.println(F("=============================="));
  Serial.println();
}

void displayCurrentMenu() {
  switch (currentMenu) {
    case MENU_MAIN:
      displayMainStatus();
      break;
    case MENU_BUTTONS:
      displayButtonStatus();
      break;
    case MENU_STICKS:
      displaySticksStatus();
      break;
    case MENU_TRIGGERS:
      displayTriggersStatus();
      break;
    case MENU_IMU:
      displayIMUStatus();
      break;
    case MENU_BATTERY:
      displayBatteryStatus();
      break;
  }
}

void displayMainStatus() {
  Serial.println(F("=== CONTROLLER STATUS ==="));
  Serial.print(F("Connection: "));
  if (controller.isConnected()) {
    Serial.println(F("CONNECTED ✓"));
  } else {
    Serial.println(F("DISCONNECTED ✗"));
  }
  
  Serial.print(F("Battery: "));
  Serial.print(controller.getBatteryLevel());
  Serial.println(F("%"));
  
  Serial.println(F("Press numbers 2-6 to view details"));
}

void displayButtonStatus() {
  Serial.println(F("=== BUTTON STATUS ==="));
  
  // Face buttons
  Serial.print(F("Face: "));
  if (controller.getButton(BTN_CROSS)) Serial.print(F("X "));
  if (controller.getButton(BTN_CIRCLE)) Serial.print(F("O "));
  if (controller.getButton(BTN_SQUARE)) Serial.print(F("▢ "));
  if (controller.getButton(BTN_TRIANGLE)) Serial.print(F("△ "));
  Serial.println();
  
  // Shoulder buttons
  Serial.print(F("Shoulders: "));
  if (controller.getButton(BTN_L1)) Serial.print(F("L1 "));
  if (controller.getButton(BTN_R1)) Serial.print(F("R1 "));
  if (controller.getButton(BTN_L3)) Serial.print(F("L3 "));
  if (controller.getButton(BTN_R3)) Serial.print(F("R3 "));
  Serial.println();
  
  // Menu buttons
  Serial.print(F("Menu: "));
  if (controller.getButton(BTN_OPTIONS)) Serial.print(F("Options "));
  if (controller.getButton(BTN_CREATE)) Serial.print(F("Create "));
  if (controller.getButton(BTN_PS)) Serial.print(F("PS "));
  if (controller.getButton(BTN_TOUCHPAD)) Serial.print(F("TouchPad "));
  Serial.println();
  
  // D-Pad
  Serial.print(F("D-Pad: "));
  if (controller.isDPadPressed(DPAD_UP)) Serial.print(F("↑ "));
  if (controller.isDPadPressed(DPAD_DOWN)) Serial.print(F("↓ "));
  if (controller.isDPadPressed(DPAD_LEFT)) Serial.print(F("← "));
  if (controller.isDPadPressed(DPAD_RIGHT)) Serial.print(F("→ "));
  Serial.println();
}

void displaySticksStatus() {
  Serial.println(F("=== ANALOG STICKS ==="));
  
  int lx = controller.getLeftStickX();
  int ly = controller.getLeftStickY();
  int rx = controller.getRightStickX();
  int ry = controller.getRightStickY();
  
  Serial.print(F("Left:  X="));
  Serial.print(lx);
  Serial.print(F(" Y="));
  Serial.println(ly);
  
  Serial.print(F("Right: X="));
  Serial.print(rx);
  Serial.print(F(" Y="));
  Serial.println(ry);
  
  // Calculate magnitudes
  float lMag = sqrt((lx * lx) + (ly * ly));
  float rMag = sqrt((rx * rx) + (ry * ry));
  
  Serial.print(F("Left Magnitude: "));
  Serial.print(lMag, 0);
  Serial.print(F(" Right Magnitude: "));
  Serial.println(rMag, 0);
}

void displayTriggersStatus() {
  Serial.println(F("=== TRIGGERS ==="));
  
  uint8_t l2 = controller.getL2Trigger();
  uint8_t r2 = controller.getR2Trigger();
  
  Serial.print(F("L2: "));
  Serial.print(l2);
  Serial.print(F(" ["));
  for (int i = 0; i < (l2 / 16); i++) Serial.print(F("="));
  Serial.println(F("]"));
  
  Serial.print(F("R2: "));
  Serial.print(r2);
  Serial.print(F(" ["));
  for (int i = 0; i < (r2 / 16); i++) Serial.print(F("="));
  Serial.println(F("]"));
}

void displayIMUStatus() {
  Serial.println(F("=== IMU SENSORS ==="));
  
  Serial.print(F("Accel X: "));
  Serial.print(controller.getAccelX());
  Serial.print(F(" Y: "));
  Serial.print(controller.getAccelY());
  Serial.print(F(" Z: "));
  Serial.println(controller.getAccelZ());
  
  Serial.print(F("Gyro  X: "));
  Serial.print(controller.getGyroX());
  Serial.print(F(" Y: "));
  Serial.print(controller.getGyroY());
  Serial.print(F(" Z: "));
  Serial.println(controller.getGyroZ());
}

void displayBatteryStatus() {
  Serial.println(F("=== BATTERY STATUS ==="));
  
  uint8_t level = controller.getBatteryLevel();
  
  Serial.print(F("Level: "));
  Serial.print(level);
  Serial.println(F("%"));
  
  Serial.print(F("Bar: ["));
  for (int i = 0; i < 20; i++) {
    if (i < (level / 5)) {
      Serial.print(F("="));
    } else {
      Serial.print(F("-"));
    }
  }
  Serial.println(F("]"));
  
  Serial.print(F("Status: "));
  if (level > 75) {
    Serial.println(F("Good ✓"));
  } else if (level > 25) {
    Serial.println(F("Medium ⚠"));
  } else {
    Serial.println(F("Low ✗"));
  }
  
  Serial.print(F("Charging: "));
  if (controller.isCharging()) {
    Serial.println(F("Yes (Charging)"));
  } else {
    Serial.println(F("No (On Battery)"));
  }
}
