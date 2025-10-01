#include "ESPNowSimple.h"

String ESPNowSimple::lastMessage = "";

void ESPNowSimple::OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  lastMessage = String((const char*)incomingData).substring(0, len);
}

// Receiver constructor
ESPNowSimple::ESPNowSimple() {
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);
  isSender = false;
}

// Sender constructor
ESPNowSimple::ESPNowSimple(const uint8_t mac[6]) {
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  memcpy(peerMac, mac, 6);
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, mac, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
  }
  isSender = true;
}

void ESPNowSimple::sendMessage(const String &msg) {
  if (isSender) {
    esp_now_send(peerMac, (uint8_t*)msg.c_str(), msg.length() + 1);
  }
}

String ESPNowSimple::message() {
  return lastMessage;
}
