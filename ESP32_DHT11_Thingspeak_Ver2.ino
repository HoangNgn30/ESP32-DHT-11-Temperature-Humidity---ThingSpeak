#include <DHT.h>
#include <WiFi.h>
#include <HTTPClient.h>
//#include <Arduino_JSON.h>   

String writeAPIKey = "96SJADZMOXGNIHXS";   // Write API Key 
String readAPIKey  = "8774K090ZZDQJJ7X";   // Read API Key 
String channelID   = "3083941";            // Channel ID
String serverName  = "http://api.thingspeak.com/update?api_key=" + writeAPIKey;

unsigned long lastTime = 0;
const unsigned long timerDelay = 3000; // 3 seconds

const char *ssid =  "ESP32";     
const char *pass =  "99999999";   

#define DHTPIN 4        
DHT dht(DHTPIN, DHT11);

WiFiClient client;
HTTPClient http;

void setup() {
  Serial.begin(115200);

  // Connect to WiFi
  WiFi.begin(ssid, pass);
  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  // Initialize the DHT sensor
  dht.begin();
}

void loop() {
  if (millis() - lastTime >= timerDelay) {
    if (WiFi.status() == WL_CONNECTED) {
      // Đọc dữ liệu từ DHT11
      float temperature = dht.readTemperature();
      float humidity = dht.readHumidity();

      if (isnan(temperature) || isnan(humidity)) {
        Serial.println("Failed to read from DHT sensor!");
        return;
      }

      // In ra kết quả trước khi gửi lên ThingSpeak
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" *C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      // Gửi dữ liệu lên ThingSpeak
      String serverPath = serverName + "&field1=" + String(temperature) + "&field2=" + String(humidity);
      http.begin(client, serverPath.c_str());
      int httpResponseCode = http.GET();
      http.end();

      // ---- Lấy dữ liệu mới nhất từ ThingSpeak ----
      String readURL = "http://api.thingspeak.com/channels/" + channelID + "/feeds/last.json?api_key=" + readAPIKey;
      http.begin(client, readURL.c_str());
      int httpGetCode = http.GET();

      if (httpGetCode > 0) {
        String payload = http.getString();
        Serial.println("Latest Data from ThingSpeak:");
        Serial.println(payload);
      } else {
        Serial.print("Error reading data: ");
        Serial.println(httpGetCode);
      }
      http.end();
    } else {
      Serial.println("WiFi Disconnected");
    }
    lastTime = millis();
  }
}
