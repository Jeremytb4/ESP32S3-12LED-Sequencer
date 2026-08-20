/*
 * ESP32S3 12 LED Sequencer
 * Controls 12 LEDs with serial input control and analogue inputs
 * 
 * GPIO Pin Mapping (adjustable based on your hardware):
 * LED 1-12: GPIO 16,17,18,19,20,21,40,41,42,45,46,47
 * Analogue inputs:
 *   Revs  -> REV_PIN (mapped 0..6000)
 *   Prop  -> PROP_PIN (mapped 0..6000)
 * 
 * Serial Input Format: XX.XX (two decimal places)
 * Example: 5.00 = 1st LED on
 *          4.58 = 2nd LED on
 *          0.00 = 12th LED on
 */

// LED Pin Definitions
const int NUM_LEDS = 12;
const int ledPins[NUM_LEDS] = {16, 17, 18, 19, 20, 21, 40, 41, 42, 45, 46, 47};

// Analogue input pin definitions (adjust as needed for your board)
const int REV_PIN = 34;   // Revs analog input (change if it conflicts)
const int PROP_PIN = 35;  // Prop analog input (change if it conflicts)

// ADC and input scaling
const int ADC_MAX = 4095;     // Typical 12-bit ADC max for ESP32 (adjust if different)
const int ANALOG_MAX = 6000;  // User-specified analog max range (0..6000)

// Serial input variables
char serialInput[10];
int inputIndex = 0;
float inputValue = 0.0; // Range: 0.00 to 5.00
int activeLed = 0; // Which LED is currently on (0-11)
bool useSerialInput = false; // Flag to use serial input instead of analog

void setup() {
  // Initialize serial
  Serial.begin(115200);
  delay(1000);
  
  // Initialize all LED pins as outputs (active low - set HIGH to turn off)
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], HIGH);  // Active low: HIGH = OFF
  }

  // Configure analog pins as inputs (ESP32 analog pins are input by default)
  pinMode(REV_PIN, INPUT);
  pinMode(PROP_PIN, INPUT);
  
  Serial.println("ESP32S3 12 LED Sequencer Started");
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
        useSerialInput = true; // Use serial input mode
        inputIndex = 0; // Reset for next input
      }
      Serial.println();
    }
    else if ((inChar >= '0' && inChar <= '9') || inChar == '.') {
      // Handle valid characters (digits and decimal point)
      if (inputIndex < 9) { // Leave room for null terminator
        serialInput[inputIndex] = inChar;
        inputIndex++;
        Serial.print(inChar); // Echo input
      }
    }
    else if (inChar == '\b' || inChar == 127) {
      // Handle backspace
      if (inputIndex > 0) {
        inputIndex--;
        Serial.print("\b \b");
      }
    }
  }
  
  // If no serial input received, use analog inputs
  if (!useSerialInput) {
    computeInputFromAnalogs();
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
  activeLed = map((int)(inputValue * 100.0f), 500, 0, 0, NUM_LEDS - 1);
  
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

// Read analogue pins, compute Revs / Prop, avoid divide-by-zero, and set inputValue
void computeInputFromAnalogs() {
  // Read raw ADC values
  int rawRevs = analogRead(REV_PIN);
  int rawProp = analogRead(PROP_PIN);
  
  // Map ADC readings to the 0..ANALOG_MAX range
  // Use float mapping for accuracy
  float revs = ((float)rawRevs / (float)ADC_MAX) * (float)ANALOG_MAX;
  float prop = ((float)rawProp / (float)ADC_MAX) * (float)ANALOG_MAX;
  
  // Avoid division by zero; if prop is zero set inputValue to zero and optionally warn
  if (prop <= 0.0f) {
    // Option: you could set inputValue to a large value, or leave previous; here we set 0
    inputValue = 0.0f;
    // Only print a message occasionally if you want; commenting out to avoid serial spam
    // Serial.println("Warning: Prop is zero - skipping ratio calculation");
  } else {
    inputValue = revs / prop;
  }
  
  // Constrain input to expected 0.0 - 5.0 range used by the LED mapping
  if (inputValue < 0.0f) inputValue = 0.0f;
  if (inputValue > 5.0f) inputValue = 5.0f;
  
  // Map inputValue to LED index (same mapping as serial input)
  activeLed = map((int)(inputValue * 100.0f), 500, 0, 0, NUM_LEDS - 1);
  if (activeLed >= NUM_LEDS) activeLed = NUM_LEDS - 1;
  if (activeLed < 0) activeLed = 0;
  
  // (Optional) Debug print — uncomment when you need to see analog values
  // Serial.print("Revs: "); Serial.print(revs);
  // Serial.print(" Prop: "); Serial.print(prop);
  // Serial.print(" Input: "); Serial.println(inputValue, 3);
}

// Update LED display - only one LED on at a time (active low)
void updateLeds() {
  allLedsOff();
  
  // Light up only the active LED (active low: set LOW to turn ON)
  digitalWrite(ledPins[activeLed], LOW);
}

// Utility functions
void allLedsOff() {
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(ledPins[i], HIGH);  // Active low: HIGH = OFF
  }
}

void allLedsOn() {
  for (int i = 0; i < NUM_LEDS; i++) {
    digitalWrite(ledPins[i], LOW);  // Active low: LOW = ON
  }
}
