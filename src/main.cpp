// ECSE3038 Lab 4 – ESP32 retrieves API data and displays on OLED
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <U8g2lib.h>

/* WIFI */
const char* WIFI_SSID = "MonaConnect";
const char* WIFI_PASS = "";

/* API */
const char* API_URL = "https://ecse3038-lab5-tester.onrender.com/message";
const char* API_KEY = "Morgan#5028";

/* OLED */
#define OLED_CS   14
#define OLED_DC   27
#define OLED_RST  33

U8G2_SSD1309_128X64_NONAME0_F_4W_HW_SPI oled(
  U8G2_R0, OLED_CS, OLED_DC, OLED_RST
);

/* TIMING */
unsigned long lastRequest = 0;
const unsigned long interval = 3000; //3seconds (request time)

void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void setupOLED() {
  oled.begin();
  oled.setContrast(255);

  oled.clearBuffer();
  oled.setFont(u8g2_font_6x12_tf);
  oled.drawStr(0, 20, "Connecting...");
  oled.sendBuffer();
}

void displayMessage(String line1, String line2) {
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x12_tf);

  oled.drawStr(0, 20, line1.c_str());
  oled.drawStr(0, 40, line2.c_str());

  oled.sendBuffer();
}

void fetchMessage() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.begin(client, API_URL);
  http.addHeader("api-key", API_KEY);

  int httpCode = http.GET();

  if (httpCode > 0) {
    Serial.print("HTTP Code: ");
    Serial.println(httpCode);

    String payload = http.getString();
    Serial.println(payload);

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (error) {
      Serial.println("JSON parse failed");
      return;
    }

    String line1 = doc["line_1"];
    String line2 = doc["line_2"];

    displayMessage(line1, line2);

  } else {
    Serial.print("HTTP Failed: ");
    Serial.println(http.errorToString(httpCode));
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  setupOLED();
  setupWiFi();
}

void loop() {
  if (millis() - lastRequest > interval) {
    lastRequest = millis();
    fetchMessage();
  }
}