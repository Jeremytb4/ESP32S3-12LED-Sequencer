/*
 * ESP32S3 12 LED Sequencer (active LOW)
 * Controls 12 LEDs with serial input control
 * 
 * GPIO Pin Mapping (adjustable based on your hardware):
 * LED 1-12: GPIO 16,17,18,19,20,21,40,41,42,45,46,47
 * 
 * Serial Input Format: XX.XX (two decimal places)
 * Example: 5.00 = 1st LED on
 *          4.58 = 2nd LED on
 *          0.00 = 12th LED on
 * 
 * Note: LEDs are active LOW (pin LOW = LED on, pin HIGH = LED off)
 */

// LED Pin Definitions
const int NUM_LEDS = 12;
const int ledPins[NUM_LEDS] = {16, 17, 18, 19, 20, 21, 40, 41, 42, 45, 46, 47};

// Serial input variables
char serialInput[10];
int inputIndex = 0;
float inputValue = 0.0; // Range: 0.00 to 5.00
int activeLed = 0; // Which LED is currently on (0-11)

void setup() {
  // Initialize serial
  Serial.begin(115200);
  delay(1000);
  
  // Initialize all LED pins as outputs and set them HIGH (off for active LOW)
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], HIGH); // Ensure off (active LOW)
  }
  
  Serial.println("ESP32S3 12 LED Sequencer Started (active LOW)");
  Serial.println("Send values as XX.XX (example: 5.00, 2.50, 0.00)");
  Serial.println("5.00 = 1st LED on | 0.00 = 12th LED on");
  Serial.print("Enter value: ");
}

void loop() {
  // Check for serial input
  if (Serial.available()) {
    char inChar = Serial.read();
    
    // Handle enter/newline
    if (inChar == '\n' || inChar == '\r') {
      if (inputIndex > 0) {
        serialInput[inputIndex] = '\0'; // Null terminate the string
        processSerialInput();
        inputIndex = 0; // Reset for next input
      }
      Serial.println();
      return;
    }
    
    // Handle valid characters (digits and decimal point)
    if ((inChar >= '0' && inChar <= '9') || inChar == '.') {
      if (inputIndex < 9) { // Leave room for null terminator
        serialInput[inputIndex] = inChar;
        inputIndex++;
        Serial.print(inChar); // Echo input
      }
    }
    // Handle backspace
    else if (inChar == '\b' || inChar == 127) {
      if (inputIndex > 0) {
        inputIndex--;
        Serial.print("\b \b");
      }
    }
  }
  
  // Update LED display based on current input value
  updateLeds();
}

// Process the serial input and calculate which LED to light
void processSerialInput() {
  inputValue = atof(serialInput);
  
  // Constrain input to valid range (0.00 to 5.00)
  if (inputValue < 0.0) inputValue = 0.0;
  if (inputValue > 5.0) inputValue = 5.0;
  
  // Map input value (0.00-5.00) to LED index (0-11)
  // 5.00 = LED 0 (1st LED), 0.00 = LED 11 (12th LED)
  activeLed = map(inputValue * 100, 500, 0, 0, NUM_LEDS - 1);
  
  // Ensure activeLed stays within bounds
  if (activeLed >= NUM_LEDS) activeLed = NUM_LEDS - 1;
  if (activeLed < 0) activeLed = 0;
  
  // Print feedback
  Serial.print("\nInput: ");
  Serial.print(inputValue, 2);
  Serial.print(" | LED: ");
  Serial.println(activeLed + 1); // Display as 1-12 instead of 0-11
  Serial.print("Enter value: ");
}

// Update LED display - only one LED on at a time (active LOW)
void updateLeds() {
  allLedsOff();
  
  // Light up only the active LED (LOW = on)
  digitalWrite(ledPins[activeLed], LOW);
}

// Utility functions
void allLedsOff() {
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(ledPins[i], HIGH); // HIGH = off (active LOW)
  }
}

void allLedsOn() {
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(ledPins[i], LOW); // LOW = on (active LOW)
  }
}
