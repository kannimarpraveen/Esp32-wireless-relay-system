#include <esp_now.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <Adafruit_NeoPixel.h>

#define BUTTON_PIN 4     // Push button or limit switch
#define LED_PIN    8     // Built-in RGB on GP8
#define NUM_LEDS   1

Adafruit_NeoPixel rgbLed(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

uint8_t receiverAddress[] = {0xF4, 0x65, 0x0B, 0x56, 0x78, 0x80}; // Replace with your receiver MAC
esp_now_peer_info_t peerInfo;
int lastState = HIGH;

void flashLED(uint32_t color, int duration = 300) {
  rgbLed.setPixelColor(0, color);
  rgbLed.show();
  delay(duration);
  rgbLed.setPixelColor(0, 0);  // Turn off
  rgbLed.show();
}

// ✅ Callback for delivery status
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  if (status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("SEND SUCCESS");
    flashLED(rgbLed.Color(0, 255, 0));  // Green
  } else {
    Serial.println("SEND FAILED");
    flashLED(rgbLed.Color(255, 0, 0));  // Red
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Init RGB LED
  rgbLed.begin();
  rgbLed.show();  // Ensure off initially

  Serial.println("Transmitter (C6): STARTED");

  WiFi.mode(WIFI_STA);
  esp_wifi_set_max_tx_power(82);  // Max 20.5 dBm

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    flashLED(rgbLed.Color(255, 0, 0), 1000); // Long red blink
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (!esp_now_is_peer_exist(receiverAddress)) {
    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
      Serial.println("Failed to add peer");
      flashLED(rgbLed.Color(255, 165, 0), 1000); // Orange if peer fails
      return;
    }
  }

  Serial.println("Transmitter: CONNECTED");
}

void loop() {
  int currentState = digitalRead(BUTTON_PIN);

  if (currentState != lastState) {
    lastState = currentState;

    uint8_t data = (currentState == LOW) ? 1 : 0;
    esp_now_send(receiverAddress, &data, sizeof(data));

    Serial.println(data == 1 ? "Button Pressed → Sent 1" : "Button Released → Sent 0");
    delay(100);  // debounce
  }
}
