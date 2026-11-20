# 🚗 Accessible Visual Parking Assistant (ESP32)

![Platform](https://img.shields.io/badge/Platform-ESP32-blue.svg)
![Language](https://img.shields.io/badge/Language-C%2B%2B%20%2F%20Arduino-green.svg)
![Simulation](https://img.shields.io/badge/Simulation-Wokwi-orange.svg)

🌐 **[Türkçe Dokümantasyon (README.tr.md)](README.tr.md)**

An embedded automotive safety prototype designed for **hearing-impaired drivers**, replacing traditional audible parking buzzers with a **dual-visual feedback system** consisting of a graphical TFT radar HUD and a 16-LED NeoPixel ring.

---

## 🎯 Live Simulation & Preview

* 🔗 **[Run Live Simulation on Wokwi](https://wokwi.com/projects/481063601789469697)**

| Full Circuit & Wiring | Close-Up TFT HUD & LED Ring |
| :---: | :---: |
| ![Circuit Overview](docs/circuit_overview.png) | ![Display Close-Up](docs/display_closeup.png) |

---

## 🛠️ System Overview & Engineering Highlights

The system reads real-time distance data from three rear-bumper ultrasonic sensors (Left, Center, Right) and converts proximity levels into clear visual alerts:

1. **Graphical Radar HUD (ILI9341 2.8" TFT):** Displays centimeter readings for each sensor alongside color-coded dynamic proximity arcs and status banners.
2. **Peripheral LED Warning Ring (WS2812 16-LED Ring):** Provides high-visibility peripheral color feedback (`Green` $\rightarrow$ `Yellow` $\rightarrow$ `Red`) proportional to the closest obstacle.
3. **Gear-Aware Mode (`D` / `R` Switch):** Automatically activates the radar interface when Reverse (`R`) gear is engaged and switches to standby mode in Drive (`D`).

### Key Software & Hardware Decisions
* **Optimized Screen Updates (Dirty-Rectangle):** Tracks previous sensor states (`prevZone`, `prevDist`) and redraws TFT elements only when values change, preventing SPI bus bottlenecks and screen flickering.
* **Non-Blocking Timing (`millis()`):** Avoids `delay()` calls in the main loop to keep sensor polling and warning animations responsive.
* **Clean Pin Allocation:** Uses input-only GPIOs (`34, 35, 36, 39`) for ultrasonic `ECHO` and gear switch inputs to prevent ESP32 boot conflicts.

---

## 📊 Proximity Alert Mapping

| Distance Range | Zone Status | TFT HUD Alert | NeoPixel Ring |
| :--- | :--- | :--- | :--- |
| **`> 120 cm`** | Safe (`GUVENLI`) | Green Radar Arcs | Solid Green |
| **`41 cm – 120 cm`** | Caution (`DIKKAT`) | Yellow Warning Box | Progressive Yellow |
| **`≤ 40 cm`** | Critical (`DUR!`) | Flashing Red/White Alert | Flashing Red |

---

## 🔌 Hardware Pinout

| Component | Pin | ESP32 GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **ILI9341 TFT** | `CS` / `DC` / `RST` | `15` / `2` / `4` | Hardware SPI Control |
| **ILI9341 TFT** | `MOSI` / `SCK` | `23` / `18` | Hardware SPI Data |
| **Left Ultrasonic** | `TRIG` / `ECHO` | `13` / `34` | Input-only Echo |
| **Center Ultrasonic** | `TRIG` / `ECHO` | `14` / `35` | Input-only Echo |
| **Right Ultrasonic** | `TRIG` / `ECHO` | `27` / `39` | Input-only Echo |
| **WS2812 LED Ring** | `DIN` | `16` | 16-LED Visual Alert Ring |
| **Gear Selector** | `OUT` | `36` | `HIGH` = Reverse (`R`), `LOW` = Drive (`D`) |
