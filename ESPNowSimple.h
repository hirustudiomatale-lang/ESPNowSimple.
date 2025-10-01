#ifndef ESP_NOW_SIMPLE_H
#define ESP_NOW_SIMPLE_H

#include <WiFi.h>
#include <esp_now.h>

class ESPNowSimple {
  private:
    uint8_t peerMac[6];
    bool isSender;
    static String lastMessage;
    static void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len);

  public:
    // Receiver
    ESPNowSimple();
    // Sender
    ESPNowSimple(const uint8_t mac[6]);

    void sendMessage(const String &msg);
    String message();
};

#endif
