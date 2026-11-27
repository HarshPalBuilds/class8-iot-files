#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
String firebaseURL = "https://YOUR-PROJECT-ID-default-rtdb.firebaseio.com/";

#define LIGHT_PIN  D1
#define FAN_PIN    D5
#define PIR_PIN    D6
#define BUZZER_PIN D7
#define DHTPIN     D2

DHT dht(DHTPIN, DHT11);
WiFiClientSecure client;
HTTPClient http;
int alarmOn = 0;

// Finds the number stored against a key in the reply
int getField(String data, String key) {
  int pos = data.indexOf("\"" + key + "\":");
  if (pos < 0) return 0;
  return data.substring(pos + key.length() + 3).toInt();
}

void setup() {
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);
  Serial.begin(115200);
  dht.begin();
  client.setInsecure();
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected!");
}

void loop() {
  // 1. Read the commands from Firebase
  http.begin(client, firebaseURL + "home.json");
  int code = http.GET();
  if (code == 200) {
    String data = http.getString();
    digitalWrite(LIGHT_PIN, getField(data, "light"));
    digitalWrite(FAN_PIN, getField(data, "fan"));
    alarmOn = getField(data, "alarm");
  }
  http.end();

  // 2. Read the sensors
  float t = dht.readTemperature();
  int motion = 0;
  if (alarmOn == 1 && digitalRead(PIR_PIN) == HIGH) {
    motion = 1;
  }
  digitalWrite(BUZZER_PIN, motion);

  // 3. Send the sensor data to Firebase
  if (!isnan(t)) {
    String json = "{\"temperature\":" + String(t, 1) +
                  ",\"motion\":" + String(motion) + "}";
    http.begin(client, firebaseURL + "home.json");
    int code2 = http.sendRequest("PATCH", json);
    Serial.println(code2);
    http.end();
  }
  delay(1000);
}
