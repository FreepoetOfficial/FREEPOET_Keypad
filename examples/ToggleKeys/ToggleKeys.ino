/**
 * ToggleKeys.ino
 * Toggle LED on/off each time a key is pressed.
 * Demonstrates using block reads and maintaining local toggle state.
 */

#include <FREEPOET_keypad.h>

FREEPOET_keypad pad;

uint8_t prevKeys[PAD_GRID_KEY_COUNT];
bool ledState[PAD_GRID_KEY_COUNT];

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) { delay(10); }  // also run without a serial monitor

  Serial.println("FREEPOET_keypad Toggle Keys Example");
  if (!pad.begin()) {
    Serial.println("ERROR: device not found!");
    while (1) { delay(1000); }
  }

  pad.clearLeds();
  pad.showLeds();

  memset(prevKeys, 0, sizeof(prevKeys));
  memset(ledState, 0, sizeof(ledState));

  Serial.println("Press keys to toggle LEDs on/off...");
}

void loop() {
  uint8_t curKeys[PAD_GRID_KEY_COUNT];
  if (!pad.readAllKeys(curKeys)) {
    delay(50);
    return;
  }

  bool changed = false;
  for (uint8_t i = 0; i < PAD_GRID_KEY_COUNT; i++) {
    if (curKeys[i] && !prevKeys[i]) {
      ledState[i] = !ledState[i];
      changed = true;
      Serial.print("Toggle key ");
      Serial.print(i);
      Serial.print(" -> ");
      Serial.println(ledState[i] ? "ON" : "OFF");
    }
    prevKeys[i] = curKeys[i];
  }

  if (changed) {
    uint8_t levels[PAD_GRID_KEY_COUNT];
    uint8_t packed[PAD_GRID_PACKED_FRAME_BYTES];
    for (uint8_t i = 0; i < PAD_GRID_KEY_COUNT; i++) {
      levels[i] = ledState[i] ? 10 : 0;
    }
    FREEPOET_keypad::packLevels(levels, PAD_GRID_KEY_COUNT, packed);
    pad.setFullFrame(packed);
    pad.showLeds();
  }

  delay(20);
}
