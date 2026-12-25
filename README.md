# OT Sentinel

Dual-node **ESP32 + DHT11** environmental monitoring system transmitting telemetry over **UDP (port 4210)** to an **SSD1306 128×64 OLED** monitor with threshold alerts and **ArduinoOTA** updates.

![ESP32](https://img.shields.io/badge/MCU-ESP32-000?logo=espressif) ![Arduino](https://img.shields.io/badge/firmware-Arduino%20C%2B%2B-00979D?logo=arduino) ![UDP](https://img.shields.io/badge/transport-UDP%204210-blue) ![OLED](https://img.shields.io/badge/display-SSD1306%20128x64-informational)

---

## ✨ Features

**Sensor Node (`OT-SENSOR-01`)**
- Reads temperature and humidity from a **DHT11** sensor on `GPIO18`
- Broadcasts `"temperature,humidity"` packets over Wi-Fi **UDP broadcast (`255.255.255.255:4210`)**
- Built-in **ArduinoOTA** support for wireless firmware updates

**Monitor Node (`OT-MONITOR-01`)**
- Listens on **UDP port 4210** and renders live telemetry on an **SSD1306 128×64 I²C OLED** (`SDA=GPIO21`, `SCL=GPIO22`)
- Configurable alert thresholds (**35.0 °C** temperature, **80.0 %RH** humidity)
- **Offline detection** after **7000 ms** without incoming packets
- Built-in **ArduinoOTA** support

---

## 🚀 Quick Start

1. Open the Arduino IDE and install the required libraries:
   - **DHT sensor library** (for `OT_SENSOR_01`)
   - **Adafruit GFX Library** & **Adafruit SSD1306** (for `OT_MONITOR_01`)
2. Update the Wi-Fi SSID, Wi-Fi password, and OTA password at the top of each sketch.
3. Flash **`firmware/OT_SENSOR_01/OT_SENSOR_01.ino`** to ESP32 #1.
4. Flash **`firmware/OT_MONITOR_01/OT_MONITOR_01.ino`** to ESP32 #2.
5. Connect both nodes to the same Wi-Fi network and verify readings on the OLED and Serial Monitor.

> **Security note:** Replace the placeholder Wi-Fi and OTA passwords in both `.ino` files before deploying on a shared network.

---

## 📁 Folder Structure

```text
OT-Sentinel/
├── docs/
│   ├── DHT11_OT_Sentinel_Final_Report_8_Pages.pdf   # Final 8-page project report
│   └── DHT11_OT_Sentinel_Project_Presentation.pptx  # Project presentation slides
└── firmware/
    ├── OT_SENSOR_01/OT_SENSOR_01.ino                # Sensor node (DHT11 + UDP TX + OTA)
    └── OT_MONITOR_01/OT_MONITOR_01.ino              # Monitor node (UDP RX + OLED + OTA)
```

---

## 🔌 Pinout & Config

| Node | Component / Parameter | Pin / Value |
| :--- | :--- | :--- |
| `OT-SENSOR-01` | DHT11 Data | `GPIO18` |
| `OT-SENSOR-01` | Status LED | `GPIO2` |
| `OT-MONITOR-01` | OLED I²C `SDA` / `SCL` | `GPIO21` / `GPIO22` |
| `OT-MONITOR-01` | OLED Power | `3V3` / `GND` |
| `OT-MONITOR-01` | Alert Thresholds | `35.0 °C` / `80.0 %RH` |
| Both | UDP Port | `4210` |
| `OT-MONITOR-01` | Offline Timeout | `7000 ms` |

---

## 📚 Documentation

- **Final Report (PDF):** [`docs/DHT11_OT_Sentinel_Final_Report_8_Pages.pdf`](docs/DHT11_OT_Sentinel_Final_Report_8_Pages.pdf)
- **Presentation (PPTX):** [`docs/DHT11_OT_Sentinel_Project_Presentation.pptx`](docs/DHT11_OT_Sentinel_Project_Presentation.pptx)
