
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <string.h>

// =================================
// RIGHT ESP32 - WIRELESS CONTROLLER
// =================================

#define NUM_ROWS 5
#define NUM_COLS 6

#define WIFI_CHANNEL 1

const uint8_t rowPins[NUM_ROWS] = {
  7, 8, 9, 10, 11
};

const uint8_t colPins[NUM_COLS] = {
  1, 2, 3, 4, 5, 6
};

// =================================
// LEFT ESP32 MAC ADDRESS
// REPLACE WITH YOUR LEFT MAC
// =================================

uint8_t mainMAC[] = {
  0x00, 0x00, 0x00,
  0x00, 0x00, 0x00
};

// =================================
// WIRELESS PACKET
// =================================

struct KeyPacket {
  uint32_t keys;
};

KeyPacket packet;

// =================================
// MATRIX SCANNER
// =================================

uint32_t scanMatrix() {

  uint32_t result = 0;

  for (int r = 0; r < NUM_ROWS; r++) {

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

  for (int r = 0; r < NUM_ROWS; r++) {
    digitalWrite(rowPins[r], HIGH);
  }

  return result;
}

// =================================
// ESP-NOW SEND CALLBACK
// =================================

void onDataSent(
  const wifi_tx_info_t *info,
  esp_now_send_status_t status
) {
  // Status can be checked for diagnostics.
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  // Configure matrix
  for (int r = 0; r < NUM_ROWS; r++) {
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }

  for (int c = 0; c < NUM_COLS; c++) {
    pinMode(colPins[c], INPUT_PULLUP);
  }

  // Initialize Wi-Fi
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  esp_wifi_set_channel(
    WIFI_CHANNEL,
    WIFI_SECOND_CHAN_NONE
  );

  Serial.print("RIGHT MAC: ");
  Serial.println(WiFi.macAddress());

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    while (true) delay(1000);
  }

  esp_now_register_send_cb(onDataSent);

  // Register left controller as peer
  esp_now_peer_info_t peer = {};

  memcpy(peer.peer_addr, mainMAC, 6);

  peer.channel = WIFI_CHANNEL;
  peer.ifidx = WIFI_IF_STA;
  peer.encrypt = false;

  if (esp_now_add_peer(&peer) != ESP_OK) {
    Serial.println("Failed to add main controller");
    while (true) delay(1000);
  }

  Serial.println("RIGHT KEYBOARD READY");
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  packet.keys = scanMatrix();

  esp_now_send(
    mainMAC,
    (uint8_t *)&packet,
    sizeof(packet)
  );

  delay(10);
}
