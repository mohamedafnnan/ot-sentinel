
#include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <DHT.h>

#define DHT_PIN 18
#define DHT_TYPE DHT11
#define LED_PIN 2

const char* ssid = "Phone";
const char* wifiPassword = "password";
const char* otaPassword = "7410";

const unsigned int UDP_PORT = 4210;
const char* broadcastIP = "255.255.255.255";

DHT dht(DHT_PIN, DHT_TYPE);
WiFiUDP udp;

unsigned long lastRead = 0;

void setupOTA() {
  ArduinoOTA.setHostname("OT-SENSOR-01");
  ArduinoOTA.setPassword(otaPassword);

  ArduinoOTA.onStart([]() {
    Serial.println("OTA update started");
  });

  ArduinoOTA.onEnd([]() {
    Serial.println("\nOTA update complete");
  });

  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("OTA error: %u\n", error);
  });

  ArduinoOTA.begin();
  Serial.println("OTA ready: OT-SENSOR-01.local");
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname("OT-SENSOR-01");
  WiFi.begin(ssid, wifiPassword);

  Serial.print("Connecting to hotspot");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nSensor node connected");

  Serial.print("Hostname: ");
  Serial.println(WiFi.getHostname());

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  udp.begin(UDP_PORT);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  connectWiFi();
  setupOTA();
}

void loop() {
  ArduinoOTA.handle();

  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, LOW);
    WiFi.reconnect();
    delay(100);
    return;
  }

  if (millis() - lastRead < 2000) {
    delay(5);
    return;
  }

  lastRead = millis();

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 read failed");
    return;
  }

  char message[64];

  snprintf(message, sizeof(message), "%.1f,%.1f",
           temperature, humidity);

  udp.beginPacket(broadcastIP, UDP_PORT);
  udp.print(message);

  int sent = udp.endPacket();

  if (sent == 1) {
    Serial.printf(
      "Actual: %.1f C | Humidity: %.1f %% | Sent\n",
      temperature,
      humidity
    );

    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
  } else {
    Serial.println("UDP send failed");
  }
}
