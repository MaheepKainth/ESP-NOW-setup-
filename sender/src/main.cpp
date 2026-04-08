#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

#define BTN_PIN 4

uint8_t receiverMAC[] = {0xb0, 0xcb, 0xd8, 0x89, 0x59, 0xec};

typedef struct Message {
  bool btnPressed;
} Message;

Message msg;
esp_now_peer_info_t peerInfo;

void onSent(const uint8_t *mac, esp_now_send_status_t status) {
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Send: OK" : "Send: FAIL");
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);
  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_send_cb(onSent);
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
  Serial.println("Sender ready");
}

void loop() {
  bool raw = digitalRead(BTN_PIN);
  msg.btnPressed = !raw;
  Serial.print("BTN raw: ");
  Serial.print(raw);
  Serial.print(" | sending btnPressed: ");
  Serial.println(msg.btnPressed);
  esp_now_send(receiverMAC, (uint8_t *)&msg, sizeof(msg));
  delay(200);
}
