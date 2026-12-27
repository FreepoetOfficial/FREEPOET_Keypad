/**
 * KeyToLED.ino
 * Light up the corresponding LED when a key is pressed.
 * Uses block read for efficient key scanning.
 */

#include <FREEPOET_keypad.h>

FREEPOET_keypad pad;

uint8_t keyStates[PAD_GRID_KEY_COUNT];
uint8_t levels[PAD_GRID_KEY_COUNT];
uint8_t packed[PAD_GRID_PACKED_FRAME_BYTES];

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) { delay(10); }  // also run without a serial monitor

  Serial.println("FREEPOET_keypad KeyToLED Example");
  if (!pad.begin()) {
    Serial.println("ERROR: device not found!");
    while (1) { delay(1000); }
  }

  pad.clearLeds();
  pad.showLeds();
  Serial.println("Press keys to light LEDs...");
}

void loop() {
  // Read all 128 keys at once
  if (!pad.readAllKeys(keyStates)) {
    Serial.println("Read error");
    delay(100);
    return;
  }

  // Build the whole frame, then send it at once: much faster than 128 setLevel() calls
  for (uint8_t i = 0; i < PAD_GRID_KEY_COUNT; i++) {
    levels[i] = keyStates[i] ? 12 : 0;
  }
  FREEPOET_keypad::packLevels(levels, PAD_GRID_KEY_COUNT, packed);
  pad.setFullFrame(packed);
  pad.showLeds();

  delay(20);
}
