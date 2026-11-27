#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
String firebaseURL = "https://YOUR-PROJECT-ID-default-rtdb.firebaseio.com/";

const int ledPin = D1;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected!");
}

void loop() {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;

  http.begin(client, firebaseURL + "led.json");
  int code = http.GET();
  Serial.println(code);

  if (code == 200) {
    String value = http.getString();
    if (value == "1") {
      digitalWrite(ledPin, HIGH);
    } else {
      digitalWrite(ledPin, LOW);
    }
  }
  http.end();
  delay(1000);
}
