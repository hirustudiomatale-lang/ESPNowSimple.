#include <ESPNowSimple.h>

ESPNowSimple espNow;
const int ledPin = 48;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  String msg = espNow.message();
  if (msg == "led on") {digitalWrite(ledPin, HIGH); Serial.print("massage reciewed");}
  else if (msg == "led off"){digitalWrite(ledPin, LOW);Serial.print("massage reciewed");}
}

