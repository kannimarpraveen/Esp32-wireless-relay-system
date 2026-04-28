#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Pins
const int relayPin = 4;
const int ledPin = 2;

// LCD Setup (I2C address 0x27, adjust to 0x3F if needed)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ESP-NOW data handler
void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len > 0) {
    if (data[0] == 1) {
      Serial.println("Trigger ON: Relay and LED ON");

      digitalWrite(relayPin, LOW);   // Relay ON (active-low)
      digitalWrite(ledPin, HIGH);    // LED ON

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("SIGNAL RECEIVED");
      lcd.setCursor(7,1);
      lcd.print("^o^");
    } else if (data[0] == 0) {
      Serial.println("Trigger OFF: Relay and LED OFF");

      digitalWrite(relayPin, HIGH);  // Relay OFF
      digitalWrite(ledPin, LOW);     // LED OFF

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("WAITING FOR");
      lcd.setCursor(0, 1);
      lcd.print("SIGNAL ... ^_^");
    } else {
      Serial.print("Unknown signal: ");
      Serial.println(data[0]);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // Relay & LED setup
  pinMode(relayPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(relayPin, HIGH); // OFF initially
  digitalWrite(ledPin, LOW);    // OFF initially

  // LCD setup (I2C pins: SDA = 25, SCL = 26)
  Wire.begin(25, 26);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("REC: STARTED");
  lcd.setCursor(7,1);
  lcd.print("^ω^");
  delay(1500);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WAITING FOR");
  lcd.setCursor(0, 1);
  lcd.print("SIGNAL...");

  // Wi-Fi STA mode
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW init failed");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ESP-NOW Failed!");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);

  Serial.println("Receiver: READY");
  Serial.print("MAC Address: ");
  Serial.println(WiFi.macAddress());
}

void loop() {
  // Nothing needed here
}

