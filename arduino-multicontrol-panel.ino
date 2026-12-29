#include <LiquidCrystal.h>
#include <Servo.h>
#include <DHT.h>

// ==========================================
// PIN CONFIGURATION
// ==========================================

// LCD
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Joystick
const int joyX = A0;
const int joyY = A1;
const int joyButton = A2;

// Components
const int servoPin = 6;
const int dhtPin = 7;
const int fanPin = 9;
const int ledPin = 10;

// ==========================================
// SENSOR CONFIGURATION
// ==========================================

#define DHTTYPE DHT11
DHT dht(dhtPin, DHTTYPE);

// ==========================================
// COMPONENT OBJECTS
// ==========================================

Servo myServo;

// ==========================================
// VARIABLES
// ==========================================

int servoAngle = 90;
int fanSpeed = 0;

bool ledState = false;

int currentScreen = 0;
int menuSelection = 0;

const int menuItems = 4;

String menuNames[] = {
  "Sensor Monitor",
  "Servo Control",
  "Fan Control",
  "LED Control"
};

// Joystick calibration
int centerX = 512;
int centerY = 512;

// Prevent repeated joystick movements
bool xMoved = false;
bool yMoved = false;

bool lastButtonState = HIGH;

unsigned long lastSensorRead = 0;
unsigned long lastDisplayUpdate = 0;

float temperature = NAN;
float humidity = NAN;

// ==========================================
// HELPER FUNCTIONS
// ==========================================

void printLine(int row, String message) {
  lcd.setCursor(0, row);

  // Keep LCD text within 16 characters
  while (message.length() < 16) {
    message += " ";
  }

  lcd.print(message.substring(0, 16));
}

bool buttonPressed() {
  bool currentState = digitalRead(joyButton);

  if (lastButtonState == HIGH && currentState == LOW) {
    delay(30);

    if (digitalRead(joyButton) == LOW) {
      lastButtonState = LOW;
      return true;
    }
  }

  if (currentState == HIGH) {
    lastButtonState = HIGH;
  }

  return false;
}

// Returns -1 for left/up, +1 for right/down,
// and 0 when the joystick is centered.
int getAxisMovement(int pin, int center, bool &moved) {

  int reading = analogRead(pin);

  if (reading < center - 110 && !moved) {
    moved = true;
    return -1;
  }

  if (reading > center + 110 && !moved) {
    moved = true;
    return 1;
  }

  if (reading > center - 60 &&
      reading < center + 60) {
    moved = false;
  }

  return 0;
}

// ==========================================
// MAIN MENU
// ==========================================

void showMainMenu() {

  lcd.clear();

  printLine(0, "MAIN MENU");

  printLine(1, "> " + menuNames[menuSelection]);
}

void updateMainMenu() {

  int movement = getAxisMovement(
    joyY, centerY, yMoved
  );

  if (movement != 0) {

    menuSelection += movement;

    if (menuSelection < 0) {
      menuSelection = menuItems - 1;
    }

    if (menuSelection >= menuItems) {
      menuSelection = 0;
    }

    showMainMenu();
  }

  if (buttonPressed()) {

    currentScreen = menuSelection + 1;

    lcd.clear();

    xMoved = false;
    yMoved = false;

    updateScreenDisplay();
  }
}

// ==========================================
// SCREEN DISPLAY
// ==========================================

void updateScreenDisplay() {

  lcd.clear();

  switch (currentScreen) {

    case 1:
      printLine(0, "SENSOR MONITOR");
      printLine(1, "Reading...");
      break;

    case 2:
      printLine(0, "SERVO CONTROL");
      printLine(1, "Angle: " + String(servoAngle));
      break;

    case 3:
      printLine(0, "FAN CONTROL");
      printLine(1, "Speed: 0%");
      break;

    case 4:
      printLine(0, "LED CONTROL");
      printLine(1, "LED: OFF");
      break;
  }
}

// ==========================================
// TEMPERATURE & HUMIDITY
// ==========================================

void readSensor() {

  if (millis() - lastSensorRead >= 2000) {

    lastSensorRead = millis();

    float newHumidity = dht.readHumidity();
    float newTemperature = dht.readTemperature();

    if (!isnan(newHumidity) &&
        !isnan(newTemperature)) {

      humidity = newHumidity;
      temperature = newTemperature;
    }
  }
}

void updateSensorDisplay() {

  readSensor();

  if (millis() - lastDisplayUpdate >= 500) {

    lastDisplayUpdate = millis();

    if (isnan(temperature) || isnan(humidity)) {
      printLine(1, "Sensor Error");
      return;
    }

    // Example: T:24.5C H:50%
    String line =
      "T:" + String(temperature, 1) +
      "C H:" + String(humidity, 0) + "%";

    printLine(1, line);
  }
}

// ==========================================
// SERVO CONTROL
// ==========================================

void updateServoControl() {

  int movement = getAxisMovement(
    joyX, centerX, xMoved
  );

  if (movement != 0) {

    servoAngle += movement * 5;

    servoAngle = constrain(
      servoAngle, 0, 180
    );

    myServo.write(servoAngle);

    printLine(
      1,
      "Angle: " + String(servoAngle) + " deg"
    );
  }

  if (buttonPressed()) {
    returnToMenu();
  }
}

// ==========================================
// FAN CONTROL
// ==========================================

void updateFanControl() {

  int movement = getAxisMovement(
    joyX, centerX, xMoved
  );

  if (movement != 0) {

    fanSpeed += movement * 25;

    fanSpeed = constrain(
      fanSpeed, 0, 255
    );

    analogWrite(fanPin, fanSpeed);

    int percentage = map(
      fanSpeed, 0, 255, 0, 100
    );

    printLine(
      1,
      "Speed: " + String(percentage) + "%"
    );
  }

  if (buttonPressed()) {
    returnToMenu();
  }
}

// ==========================================
// LED CONTROL
// ==========================================

void updateLEDControl() {

  int movement = getAxisMovement(
    joyX, centerX, xMoved
  );

  if (movement != 0) {

    ledState = (movement > 0);

    digitalWrite(
      ledPin,
      ledState ? HIGH : LOW
    );

    printLine(
      1,
      ledState ? "LED: ON" : "LED: OFF"
    );
  }

  if (buttonPressed()) {
    returnToMenu();
  }
}

// ==========================================
// RETURN TO MAIN MENU
// ==========================================

void returnToMenu() {

  currentScreen = 0;

  xMoved = false;
  yMoved = false;

  showMainMenu();
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Serial.begin(9600);

  // Initialize LCD
  lcd.begin(16, 2);

  // Initialize joystick
  pinMode(joyButton, INPUT_PULLUP);

  // Initialize LED
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  // Initialize fan
  pinMode(fanPin, OUTPUT);
  analogWrite(fanPin, 0);

  // Initialize servo
  myServo.attach(servoPin);
  myServo.write(servoAngle);

  // Initialize DHT11
  dht.begin();

  // Calibrate joystick neutral position
  delay(500);

  centerX = analogRead(joyX);
  centerY = analogRead(joyY);

  lcd.clear();

  printLine(0, "ROBOTICS PANEL");
  printLine(1, "Initializing...");

  delay(1500);

  showMainMenu();
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  switch (currentScreen) {

    case 0:
      updateMainMenu();
      break;

    case 1:
      updateSensorDisplay();

      if (buttonPressed()) {
        returnToMenu();
      }
      break;

    case 2:
      updateServoControl();
      break;

    case 3:
      updateFanControl();
      break;

    case 4:
      updateLEDControl();
      break;
  }
}

