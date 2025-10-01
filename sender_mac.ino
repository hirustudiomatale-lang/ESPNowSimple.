#include <ESPNowSimple.h>

uint8_t receiverMac[6] = {0x24, 0x6F, 0x28, 0xAB, 0xCD, 0xEF}; 
ESPNowSimple espNow(receiverMac);

void setup() {
  Serial.begin(115200);
}

void loop() {
  espNow.sendMessage("led on");
  delay(1000);
  espNow.sendMessage("led off");
  delay(1000);
}
