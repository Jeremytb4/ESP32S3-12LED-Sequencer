Notes & suggestions (quick)

Pins: I used REV_PIN = 34 and PROP_PIN = 35 (common ADC-only pins on many ESP32 modules). Change them if they conflict with your LED pins or board.
ADC resolution: ADC_MAX = 4095 assumes 12-bit ADC. If you use a different resolution/attenuation, update ADC_MAX.
Behavior: Currently analog sampling runs every loop and will override serial input continuously. If you want serial input to temporarily take priority (e.g., hold for N seconds) or to add a manual toggle/button, tell me the preferred behavior and I’ll update the file.
Debugging: There are commented Serial.print lines in computeInputFromAnalogs() you can enable to see raw values.
If you want I can:

Move this change to a new branch and open a pull request instead of committing directly to main.
Modify priority logic so serial input overrides analogs for a configurable timeout.
Change default pins or scaling (e.g., map ratio to the 0..5 range differently).
What next

Test by uploading LED_Sequencer_analogs.ino to your ESP32S3, open the serial monitor (115200), and verify LEDs respond as expected when applying known voltages to Revs/Prop. Tell me any adjustments you want and I’ll update the file.
Fantastic - I'll try it when I can get some hardware together.
Great — glad that works. Quick tips for when you test with hardware:

Pins: REV_PIN = 34 and PROP_PIN = 35 are ADC-only on many ESP32 modules and won't conflict with ledPins 0–11. Change them in LED_Sequencer_analogs.ino if your wiring differs.
ADC scaling: ADC_MAX = 4095 assumes a 12-bit ADC. If you use different attenuation/resolution, update ADC_MAX.
How to test:
Wire Revs and Prop to potentiometers or known voltage dividers.
Upload LED_Sequencer_analogs.ino, open Serial Monitor at 115200.
Vary Revs and Prop; the sketch computes inputValue = Revs / Prop, constrains that to 0.00–5.00, and lights the corresponding LED.
Debugging: to see raw values, uncomment the Serial.print lines at the end of computeInputFromAnalogs().
Behavior note: analog sampling runs every loop and will drive the LEDs continuously, so serial entries will be overwritten immediately. If you want serial input to take priority (for a timeout or toggle), I can add that.
If you run into any issues or want one of those changes (serial priority, different pin choices, different scaling), tell me what you want and I’ll update the file or open a pull request/branch.
