# IoT Sensor Dashboard & Automation Project

A set of beginner-friendly IoT projects: a live sensor dashboard (web-based) and three Arduino/ESP32 sketches covering sensing, WiFi data upload, and automation logic.

---

## 📁 Repository Contents

```
├── README.md
├── dashboard.html   # Simple web dashboard showing sensor readings
├── project2.ino     # Soil Moisture Monitor + Auto-Watering Pump
├── project3.ino     # Ultrasonic Distance Sensor -> WiFi -> Adafruit IO
└── task4.ino         # Automation Logic: Temperature threshold -> LED alert
```

---

## 🖥️ dashboard.html

A simple, beginner-friendly dashboard that displays live sensor readings using:
- 3 sensor cards (Temperature, Humidity, Light) showing big readable numbers
- A live-updating line chart
- A table of recent readings
- A basic automation rule (shows an alert if temperature goes above 28°C)

Runs entirely in the browser with simulated data — no setup needed.

**How to run:** just open `dashboard.html` in any web browser (double-click the file, or right-click → Open with → your browser).

---

## 🌱 project2.ino — Soil Moisture Monitor & Auto-Watering Pump

Reads a soil moisture sensor and automatically switches a water pump (via a relay) on or off based on how dry the soil is.

**How it works:**
- Reads the analog soil moisture sensor (0–1023)
- If the reading is above `dryThreshold` (500), the soil is considered dry → pump turns ON
- Otherwise, the pump stays OFF
- Prints the live reading and pump status to the Serial Monitor

**Wiring:**
| Component | Pin |
|---|---|
| Soil moisture sensor (analog out) | A0 |
| Relay (controlling the pump) | Pin 7 |

**Board:** Arduino Uno (or any board with an analog input and digital output)

---

## 📏 project3.ino — Ultrasonic Distance Sensor with WiFi Upload

Measures distance using an ultrasonic sensor and sends each reading to an [Adafruit IO](https://io.adafruit.com/) feed over WiFi, so it can be viewed or logged remotely.

**How it works:**
- Connects the ESP32 to WiFi
- Measures distance using the ultrasonic sensor's trigger/echo pins
- Sends the reading to your Adafruit IO feed every 5 seconds via an HTTP POST request

**Wiring:**
| Component | Pin |
|---|---|
| Ultrasonic sensor — Trig | GPIO 5 |
| Ultrasonic sensor — Echo | GPIO 18 |

**Before uploading, edit these in the code:**
```cpp
const char* wifiName = "YOUR_WIFI_NAME";
const char* wifiPassword = "YOUR_WIFI_PASSWORD";
const char* aioUsername = "YOUR_ADAFRUIT_USERNAME";
const char* aioKey = "YOUR_ADAFRUIT_AIO_KEY";
```
You'll need a free [Adafruit IO](https://io.adafruit.com/) account and a feed named `distance` (or update `feedName` to match your own feed).

**Board:** ESP32 (needs WiFi)

---

## ⚙️ task4.ino — Automation Logic (Temperature Threshold)

A simple automation example: reads temperature from a DHT22 sensor, checks one condition (`temperature > 28`), and turns an LED on/off as the triggered action — printing the result to the Serial Monitor each time the state changes.

**How it works:**
- Reads temperature from the DHT22
- If temperature > `TEMP_LIMIT` (28°C) → LED turns ON, prints "TRIGGERED"
- If temperature drops back down → LED turns OFF, prints "CLEARED"
- The threshold (`TEMP_LIMIT`) is easy to change at the top of the file

**Wiring:**
| Component | Pin |
|---|---|
| DHT22 data | GPIO 4 (with a 10k pull-up resistor to 3.3V) |
| LED (+) | GPIO 2 (through a ~220 ohm resistor) |
| LED (–) | GND |

**Board:** ESP32 Dev Module (or Arduino, adjusting pin numbers as needed)

---

## 🛠️ Setup Steps for the Arduino Sketches

1. Install the **Arduino IDE**.
2. For ESP32 boards: add ESP32 support via **Boards Manager** (search "esp32" and install).
3. Install any libraries the sketch needs, via **Tools → Manage Libraries**:
   - `task4.ino` needs: `DHT sensor library` (by Adafruit) + `Adafruit Unified Sensor`
   - `project3.ino` needs: `WiFi.h` and `HTTPClient.h` (both built into the ESP32 board package — no separate install needed)
   - `project2.ino` needs no extra libraries
4. Wire up the components as described above for the sketch you're using.
5. Select the correct board and COM port under **Tools**.
6. Click **Upload**, then open the **Serial Monitor** (baud rate: 9600 for project2/project3, 115200 for task4) to see it running.

---

## 🛠️ Built With
- HTML, CSS, JavaScript (plain code, no frameworks)
- [Chart.js](https://www.chartjs.org/) for the dashboard chart
- Arduino / ESP32 (C++)
- [Adafruit IO](https://io.adafruit.com/) for cloud data logging

---

## 📌 Notes
- `dashboard.html` works fully offline with simulated data — nothing needs to be connected to try it.
- Each `.ino` file is self-contained and commented step by step, so you can follow along even as a beginner.
- Thresholds (soil dryness, temperature limit) are simple variables near the top of each file — change them to fit your own sensors and environment.
