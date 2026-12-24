#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Servo.h>

// Pin definitions
#define IR_SENSOR_ENTRY 2   // Entry gate sensor
#define IR_SENSOR_EXIT 3    // Exit gate sensor
#define SERVO_PIN_1 9       // Entrance gate servo
#define SERVO_PIN_2 10      // Exit gate servo
#define IR_SENSOR_1 6
#define IR_SENSOR_2 7
#define IR_SENSOR_3 8

// OLED display size
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_I2C_ADDRESS 0x3C

// Initialize OLED display and servo motors
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Servo entranceServo;
Servo exitServo;

// Parking slot statuses
bool slot1Occupied = false;
bool slot2Occupied = false;
bool slot3Occupied = false;

// Time tracking variables
unsigned long slot1EntryTime = 0;
unsigned long slot2EntryTime = 0;
unsigned long slot3EntryTime = 0;
const unsigned long TIME_LIMIT = 10000; // Example: 10 seconds for testing

void setup() {
  // Initialize Serial Monitor
  Serial.begin(9600);
  Serial.println("Initializing system...");
  // Initialize IR sensors
  pinMode(IR_SENSOR_1, INPUT);
  pinMode(IR_SENSOR_2, INPUT);
  pinMode(IR_SENSOR_3, INPUT);
  pinMode(IR_SENSOR_ENTRY, INPUT);
  pinMode(IR_SENSOR_EXIT, INPUT);
  // Attach servo motors
  entranceServo.attach(SERVO_PIN_1);
  exitServo.attach(SERVO_PIN_2);
  entranceServo.write(0);  // Keep the entrance gate closed initially
  exitServo.write(0);     // Keep the exit gate closed initially
  // Initialize OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS)) {
    Serial.println("OLED initialization failed!");
    while (true);
  }
  // Rotate the display by 180 degrees
  display.setRotation(2);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.display();
  Serial.println("System initialized successfully.");
}

void loop() {
  // Update parking slot statuses based on IR sensors
  slot1Occupied = digitalRead(IR_SENSOR_1) == LOW;
  slot2Occupied = digitalRead(IR_SENSOR_2) == LOW;
  slot3Occupied = digitalRead(IR_SENSOR_3) == LOW;
  // Debugging IR sensor statuses
  Serial.print("Slot 1 Status: ");
  Serial.println(slot1Occupied ? "Occupied" : "Free");
  Serial.print("Slot 2 Status: ");
  Serial.println(slot2Occupied ? "Occupied" : "Free");
  Serial.print("Slot 3 Status: ");
  Serial.println(slot3Occupied ? "Occupied" : "Free");

// Handle Slot 1
  if (slot1Occupied) {
    if (slot1EntryTime == 0) {
      slot1EntryTime = millis(); // Record the entry time
      Serial.println("Slot 1 occupied. Timer started.");
    }
  } else {
    if (slot1EntryTime > 0) {
      unsigned long parkedTime = millis() - slot1EntryTime;
      long fee = (parkedTime / 1000) * 10; // 10 Rs per second
      Serial.print("Slot 1 exit. Time: ");
      Serial.print(parkedTime / 1000);
      Serial.print(" seconds. Fee: ");
      Serial.print(fee);
      Serial.println(" Rs");
      slot1EntryTime = 0; // Reset entry time after car leaves
      // Display the charges for 5 seconds before clearing
      updateDisplay("Slot 1 exit. Charges: " + String(fee) + " Rs");
      delay(5000); // Wait for 5 seconds to display charges
      updateDisplay(""); // Clear the display after 5 seconds
    }
  }
  // Handle Slot 2
  if (slot2Occupied) {
    if (slot2EntryTime == 0) {
      slot2EntryTime = millis(); // Record the entry time
      Serial.println("Slot 2 occupied. Timer started.");
    }
  } else {
    if (slot2EntryTime > 0) {
      unsigned long parkedTime = millis() - slot2EntryTime;
      long fee = (parkedTime / 1000) * 10; // 10 Rs per second
      Serial.print("Slot 2 exit. Time: ");
      Serial.print(parkedTime / 1000);
      Serial.print(" seconds. Fee: ");
      Serial.print(fee);
      Serial.println(" Rs");
      slot2EntryTime = 0; // Reset entry time after car leaves
      // Display the charges for 5 seconds before clearing
      updateDisplay("Slot 2 exit. Charges: " + String(fee) + " Rs");
      delay(5000); // Wait for 5 seconds to display charges
      updateDisplay(""); // Clear the display after 5 seconds
    }
  }
  // Handle Slot 3
  if (slot3Occupied) {
    if (slot3EntryTime == 0) {
      slot3EntryTime = millis(); // Record the entry time
      Serial.println("Slot 3 occupied. Timer started.");
    }
  } else {
    if (slot3EntryTime > 0) {
      unsigned long parkedTime = millis() - slot3EntryTime;
      long fee = (parkedTime / 1000) * 10; // 10 Rs per second
      Serial.print("Slot 3 exit. Time: ");
      Serial.print(parkedTime / 1000);
      Serial.print(" seconds. Fee: ");
      Serial.print(fee);
      Serial.println(" Rs");
      slot3EntryTime = 0; // Reset entry time after car leaves
      // Display the charges for 5 seconds before clearing
      updateDisplay("Slot 3 exit. Charges: " + String(fee) + " Rs");
      delay(5000); // Wait for 5 seconds to display charges
      updateDisplay(""); // Clear the display after 5 seconds
    }
  }
  // Handle IR sensor logic for opening gates
  if (digitalRead(IR_SENSOR_ENTRY) == LOW) {
    entranceServo.write(90);  // Open the entrance gate when entry IR sensor detects a car
    Serial.println("Entry detected. Entrance gate opened.");
    delay(3000);             // Keep the gate open for 3 seconds
    entranceServo.write(0);  // Close the entrance gate
    Serial.println("Entrance gate closed.");
  } else if (digitalRead(IR_SENSOR_EXIT) == LOW) {
    exitServo.write(90);     // Open the exit gate when exit IR sensor detects a car
    Serial.println("Exit detected. Exit gate opened.");
    delay(3000);             // Keep the gate open for 3 seconds
    exitServo.write(0);      // Close the exit gate
    Serial.println("Exit gate closed.");
  } else {
    entranceServo.write(0);  // Keep both gates closed if no car is detected
    exitServo.write(0);
    Serial.println("No car detected. Both gates are closed.");
  }
  // Display status on OLED
  updateDisplay("");
  delay(1000); // Wait for a second before the next loop
}

// Function to update OLED display

void updateDisplay(String message) {
  display.clearDisplay();
  display.setCursor(0, 0);
  // Display slots status
  display.println("Parking Slots:");
  display.print("Slot 1: ");
  display.println(slot1Occupied ? "Occupied" : "Free");
  display.print("Slot 2: ");
  display.println(slot2Occupied ? "Occupied" : "Free");
  display.print("Slot 3: ");
  display.println(slot3Occupied ? "Occupied" : "Free");
  // Display general message
  display.setCursor(0, 40);
  display.println(message);
  display.display();
}
