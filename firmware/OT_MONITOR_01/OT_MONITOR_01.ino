/*
  DHT11 OT Sentinel - ESP32 #2 : OT-MONITOR-01
  OLED VCC -> 3V3 | GND -> GND | SDA -> GPIO21 | SCL -> GPIO22
  Receives "temperature,humidity" on UDP port 4210 and shows it on an SSD1306 128x64 OLED.
  Libraries: Adafruit GFX, Adafruit SSD1306
*/
#include <WiFi.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------- CONFIG ----------
const char* WIFI_SSID = "Phone";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* OTA_HOST  = "OT-MONITOR-01";
const char* OTA_PASS  = "ChangeThisOtaPassword";

const uint16_t UDP_PORT = 4210;
const unsigned long OFFLINE_TIMEOUT_MS = 7000;
const float TEMP_THRESHOLD = 35.0;   // deg C
const float HUM_THRESHOLD  = 80.0;   // %RH

#define SDA_PIN 21
#define SCL_PIN 22
#define LED_PIN 2
#define SCREEN_W 128
#define SCREEN_H 64
// ----------------------------

Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);
WiFiUDP udp;

bool displayOk = false;
float temperature = NAN, humidity = NAN;
unsigned long lastValidPacket = 0;
bool everReceived = false;
unsigned long ledOffAt = 0;
unsigned long lastDraw = 0;
unsigned long lastReconnect = 0;

// Scan the I2C bus and print what responds (helps debug a blank OLED)
void i2cScan() {
  Serial.println("I2C scan...");
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  Device at 0x%02X\n", addr);
      found++;
    }
  }
  if (!found) Serial.println("  No I2C devices found - check wiring/power");
}

void initDisplay() {
  Wire.begin(SDA_PIN, SCL_PIN);
  i2cScan();

  if (display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    displayOk = true;
    Serial.println("OLED OK at 0x3C");
  } else if (display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
    displayOk = true;
    Serial.println("OLED OK at 0x3D");
  } else {
    Serial.println("OLED init FAILED (tried 0x3C and 0x3D)");
    return;
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("OT-MONITOR-01");
  display.println("Starting...");
  display.display();
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(OTA_HOST);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Connected. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Wi-Fi not connected yet, will retry in loop.");
  }
}

void setupOTA() {
  ArduinoOTA.setHostname(OTA_HOST);
  ArduinoOTA.setPassword(OTA_PASS);
  ArduinoOTA.onStart([]() {
    Serial.println("OTA start");
    if (displayOk) {
      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("OTA update...");
      display.display();
    }
  });
  ArduinoOTA.onEnd([]() { Serial.println("\nOTA end"); });
  ArduinoOTA.onProgress([](unsigned int p, unsigned int t) {
    Serial.printf("OTA: %u%%\r", (p * 100) / t);
  });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("OTA error [%u]\n", e); });
  ArduinoOTA.begin();
}

void handleUDP() {
  int size = udp.parsePacket();
  if (size <= 0) return;

  char buf[32];
  int len = udp.read(buf, sizeof(buf) - 1);
  if (len <= 0) return;
  buf[len] = '\0';

  float t, h;
  if (sscanf(buf, "%f,%f", &t, &h) != 2) {
    Serial.printf("Bad packet: '%s'\n", buf);
    return;
  }
  // Basic range validation
  if (t < 0 || t > 50 || h < 0 || h > 100) {
    Serial.printf("Out-of-range packet rejected: '%s'\n", buf);
    return;
  }

  temperature = t;
  humidity = h;
  lastValidPacket = millis();
  everReceived = true;
  Serial.printf("RX from %s: T=%.1f C, H=%.1f %%\n",
                udp.remoteIP().toString().c_str(), t, h);

  digitalWrite(LED_PIN, HIGH);
  ledOffAt = millis() + 100;
}

void drawScreen() {
  if (!displayOk) return;

  bool online = everReceived && (millis() - lastValidPacket < OFFLINE_TIMEOUT_MS);
  bool warn = online && (temperature >= TEMP_THRESHOLD || humidity >= HUM_THRESHOLD);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("OT-MONITOR-01");
  display.setCursor(0, 10);
  display.print("Sensor: ");
  display.print(online ? "ONLINE" : "OFFLINE");

  display.setTextSize(2);
  display.setCursor(0, 24);
  if (online) {
    display.printf("T:%.1fC", temperature);
  } else {
    display.print("T:--.-C");
  }
  display.setCursor(0, 42);
  if (online) {
    display.printf("H:%.1f%%", humidity);
  } else {
    display.print("H:--.-%");
  }

  display.setTextSize(1);
  display.setCursor(0, 57);
  if (!online)      display.print("STATUS: NO DATA");
  else if (warn)    display.print("STATUS: WARNING!");
  else              display.print("STATUS: NORMAL");

  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  initDisplay();
  connectWiFi();
  udp.begin(UDP_PORT);
  setupOTA();
  Serial.println("OT-MONITOR-01 ready, listening on UDP 4210");
}

void loop() {
  ArduinoOTA.handle();

  if (WiFi.status() != WL_CONNECTED && millis() - lastReconnect > 10000) {
    lastReconnect = millis();
    Serial.println("Wi-Fi lost, reconnecting...");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }

  handleUDP();

  if (ledOffAt && millis() >= ledOffAt) {
    digitalWrite(LED_PIN, LOW);
    ledOffAt = 0;
  }

  if (millis() - lastDraw >= 300) {
    lastDraw = millis();
    drawScreen();
  }
}
