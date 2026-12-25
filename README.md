# OT Sentinel

DHT11-based OT Sentinel sensor and monitor firmware, final project report, and presentation.

## Repository Structure

```text
OT-Sentinel/
├── docs/
│   ├── DHT11_OT_Sentinel_Final_Report_8_Pages.pdf   # Final 8-page project report
│   └── DHT11_OT_Sentinel_Project_Presentation.pptx  # Project presentation slides
└── firmware/
    ├── OT_SENSOR_01/OT_SENSOR_01.ino                # Sensor node firmware
    └── OT_MONITOR_01/OT_MONITOR_01.ino              # Monitor node firmware
```

## Setup & Usage

1. Open the Arduino IDE (or PlatformIO) and install the required board package and sensor libraries referenced in each sketch.
2. Flash **`firmware/OT_SENSOR_01/OT_SENSOR_01.ino`** to the sensor node.
3. Flash **`firmware/OT_MONITOR_01/OT_MONITOR_01.ino`** to the monitor node.
4. Power both nodes and monitor serial output to verify readings and status.

## Documentation

- **Final Report (PDF):** [`docs/DHT11_OT_Sentinel_Final_Report_8_Pages.pdf`](docs/DHT11_OT_Sentinel_Final_Report_8_Pages.pdf)
- **Presentation (PPTX):** [`docs/DHT11_OT_Sentinel_Project_Presentation.pptx`](docs/DHT11_OT_Sentinel_Project_Presentation.pptx)
