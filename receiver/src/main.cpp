#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

#define LED_PIN 2

typedef struct Message {
  bool btnPressed;
} Message;

void onReceive(const uint8_t *mac, const uint8_t *data, int len) {
  Message msg;
  memcpy(&msg, data, sizeof(msg));
  Serial.print("Received btnPressed: ");
  Serial.println(msg.btnPressed);
  digitalWrite(LED_PIN, msg.btnPressed);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);
  Serial.println("Receiver ready");
}

void loop() {}
