
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <USB.h>
#include <USBHIDKeyboard.h>
#include <string.h>

// =================================
// LEFT ESP32 - MAIN CONTROLLER
// =================================

USBHIDKeyboard Keyboard;

#define NUM_ROWS 5
#define NUM_COLS 6
#define NUM_KEYS 30

#define LED_PIN 12
#define WIFI_CHANNEL 1

const uint8_t rowPins[NUM_ROWS] = {
  7, 8, 9, 10, 11
};

const uint8_t colPins[NUM_COLS] = {
  1, 2, 3, 4, 5, 6
};

// =================================
// LEFT KEYMAP
// Rows and columns follow schematic
// =================================

const uint8_t leftKeymap[5][6] = {
  {KEY_ESC, '1', '2', '3', '4', '5'},
  {KEY_TAB, 'q', 'w', 'e', 'r', 't'},
  {KEY_LEFT_CTRL, 'a', 's', 'd', 'f', 'g'},
  {KEY_LEFT_SHIFT, 'z', 'x', 'c', 'v', 'b'},
  {KEY_LEFT_ALT, KEY_LEFT_GUI, ' ', KEY_DOWN_ARROW,
   0, 0}
};

// =================================
// RIGHT KEYMAP
// Edit according to your layout
// =================================

const uint8_t rightKeymap[5][6] = {
  {'6', '7', '8', '9', '0', KEY_BACKSPACE},
  {'y', 'u', 'i', 'o', 'p', '\\'},
  {'h', 'j', 'k', 'l', ';', '\''},
  {'n', 'm', ',', '.', '/', KEY_RIGHT_SHIFT},
  {KEY_UP_ARROW, KEY_ENTER, KEY_LEFT_ARROW,
   KEY_RIGHT_ARROW, 0, 0}
};

// =================================
// ESP-NOW DATA
// =================================

volatile uint32_t rightKeys = 0;

uint32_t leftKeys = 0;

struct KeyPacket {
  uint32_t keys;
};

bool previousHID[256] = {false};

// =================================
// RECEIVE RIGHT HALF
// ESP32 Arduino Core 3.x
// =================================

void onDataRecv(
  const esp_now_recv_info_t *info,
  const uint8_t *data,
  int len
) {
  if (len == sizeof(KeyPacket)) {
    KeyPacket packet;
    memcpy(&packet, data, sizeof(packet));
    rightKeys = packet.keys;
  }
}

// =================================
// MATRIX SCANNER
// Assumes active-low row scanning
// with pull-up inputs on columns.
// Verify diode direction!
// =================================

uint32_t scanMatrix() {

  uint32_t result = 0;

  for (int r = 0; r < NUM_ROWS; r++) {

    // All rows inactive
    for (int i = 0; i < NUM_ROWS; i++) {
      digitalWrite(rowPins[i], HIGH);
    }

    digitalWrite(rowPins[r], LOW);
    delayMicroseconds(30);

    for (int c = 0; c < NUM_COLS; c++) {

      if (digitalRead(colPins[c]) == LOW) {
        result |= (1UL << (r * NUM_COLS + c));
      }
    }
  }

  // Return all rows to inactive state
  for (int r = 0; r < NUM_ROWS; r++) {
    digitalWrite(rowPins[r], HIGH);
  }

  return result;
}

// =================================
// USB HID OUTPUT
// Combine both halves
// =================================

void updateKeyboard() {

  uint32_t remote = rightKeys;
  uint32_t combined = leftKeys;

  bool currentHID[256] = {false};

  // Process left switches
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 6; c++) {

      int index = r * 6 + c;
      uint8_t key = leftKeymap[r][c];

      if ((combined & (1UL << index)) && key != 0) {
        currentHID[key] = true;
      }
    }
  }

  // Process right switches
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 6; c++) {

      int index = r * 6 + c;
      uint8_t key = rightKeymap[r][c];

      if ((remote & (1UL << index)) && key != 0) {
        currentHID[key] = true;
      }
    }
  }

  // Send changed key states
  for (int key = 1; key < 256; key++) {

    if (currentHID[key] && !previousHID[key]) {
      Keyboard.press(key);
    }

    if (!currentHID[key] && previousHID[key]) {
      Keyboard.release(key);
    }
  }

  memcpy(previousHID, currentHID, sizeof(currentHID));
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  // Matrix pins
  for (int r = 0; r < NUM_ROWS; r++) {
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }

  for (int c = 0; c < NUM_COLS; c++) {
    pinMode(colPins[c], INPUT_PULLUP);
  }

  // USB keyboard
  Keyboard.begin();
  USB.begin();

  // Wireless
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  esp_wifi_set_channel(
    WIFI_CHANNEL,
    WIFI_SECOND_CHAN_NONE
  );

  Serial.print("LEFT MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    while (true) delay(1000);
  }

  esp_now_register_recv_cb(onDataRecv);

  Serial.println("LEFT KEYBOARD READY");
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  leftKeys = scanMatrix();

  updateKeyboard();

  delay(5);
}
