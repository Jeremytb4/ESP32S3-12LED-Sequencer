/*
 * ESP32S3 12 LED Sequencer
 * Controls 12 LEDs with analogue inputs and prints analog values via Serial
 *
 * GPIO Pin Mapping (adjustable based on your hardware):
 * LED 1-12: GPIO 16,17,18,19,20,21,40,41,42,45,46,47
 * Analogue inputs:
 *   Revs  -> REV_PIN (mapped 0..6000)
 *   Prop  -> PROP_PIN (mapped 0..6000)
 *
 * Serial output: prints raw ADC, scaled Revs/Prop, computed inputValue, and active LED
 */

// LED Pin Definitions
const int NUM_LEDS = 12;
const int ledPins[NUM_LEDS] = {16, 17, 18, 19, 20, 21, 40, 41, 42, 45, 46, 47};

// Analogue input pin definitions (changed to GPIO 4 and 12 per your request)
const int REV_PIN = 4;    // Revs analog input
const int PROP_PIN = 12;  // Prop analog input

// ADC and input scaling
const int ADC_MAX = 4095;     // Typical 12-bit ADC max for ESP32 (adjust if different)
const int ANALOG_MAX = 6000;  // User-specified analog max range (0..6000)

// Runtime variables
float inputValue = 0.0; // Range: 0.00 to 5.00
int activeLed = 0;      // Which LED is currently on (0-11)

// Values from analog reads (for serial output)
int rawRevs = 0;
int rawProp = 0;
float revsVal = 0.0f;
float propVal = 0.0f;

void setup() {
  // Initialize serial
  Serial.begin(115200);
  delay(500);

  // Initialize all LED pins as outputs (active low - set HIGH to turn off)
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], HIGH);  // Active low: HIGH = OFF
  }

  // Configure analog pins as inputs (ESP32 analog pins are input by default)
  pinMode(REV_PIN, INPUT);
  pinMode(PROP_PIN, INPUT);

  // Optional: adjust ADC attenuation if needed for your signal range
  // If your core supports it, uncomment to allow reading up to ~3.3V
  // analogSetPinAttenuation(REV_PIN, ADC_11db);
  // analogSetPinAttenuation(PROP_PIN, ADC_11db);

  Serial.println("ESP32S3 12 LED Sequencer Started (analog-only mode)");
  Serial.println("Reading analogs and printing values...");
}

void loop() {
  // Always use analog inputs (serial input removed)
  computeInputFromAnalogs();

  // Print debug values
  Serial.print("RawRevs: ");
  Serial.print(rawRevs);
  Serial.print("  RawProp: ");
  Serial.print(rawProp);
  Serial.print("  Revs: ");
  Serial.print(revsVal, 2);
  Serial.print("  Prop: ");
  Serial.print(propVal, 2);
  Serial.print("  Input: ");
  Serial.print(inputValue, 3);
  Serial.print("  LED: ");
  Serial.println(activeLed + 1); // 1..12 for human reading

  // Update LED display based on current input value
  updateLeds();

  // Sampling/print rate; adjust as desired
  delay(200);
}

// Read analogue pins, compute Revs / Prop, avoid divide-by-zero, and set inputValue
void computeInputFromAnalogs() {
  // Read raw ADC values
  rawRevs = analogRead(REV_PIN);
  rawProp = analogRead(PROP_PIN);

  // Map ADC readings to the 0..ANALOG_MAX range (float mapping for accuracy)
  revsVal = ((float)rawRevs / (float)ADC_MAX) * (float)ANALOG_MAX;
  propVal = ((float)rawProp / (float)ADC_MAX) * (float)ANALOG_MAX;

  // Avoid division by zero; if prop is zero set inputValue to 0.0 (you can change behavior if desired)
  if (propVal <= 0.0f) {
    inputValue = 0.0f;
  } else {
    inputValue = revsVal / propVal;
  }

  // Constrain input to expected 0.0 - 5.0 range used by the LED mapping
  if (inputValue < 0.0f) inputValue = 0.0f;
  if (inputValue > 5.0f) inputValue = 5.0f;

  // Map inputValue to LED index (0..11)
  activeLed = map((int)(inputValue * 100.0f), 500, 0, 0, NUM_LEDS - 1);
  if (activeLed >= NUM_LEDS) activeLed = NUM_LEDS - 1;
  if (activeLed < 0) activeLed = 0;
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
