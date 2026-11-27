#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
String firebaseURL = "https://YOUR-PROJECT-ID-default-rtdb.firebaseio.com/";

#define DHTPIN D2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected!");
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("Sensor error!");
    delay(2000);
    return;
  }

  String json = "{\"temperature\":" + String(t, 1) +
                ",\"humidity\":" + String(h, 1) + "}";

  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.begin(client, firebaseURL + "weather.json");
  int code = http.PUT(json);
  Serial.print(json);
  Serial.print("  Response: ");
  Serial.println(code);
  http.end();

  delay(5000);
}
