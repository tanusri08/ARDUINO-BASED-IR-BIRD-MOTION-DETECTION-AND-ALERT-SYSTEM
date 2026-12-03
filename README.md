# 🐦 Arduino-Based IR Bird Motion Detection and Alert System

A low-cost Arduino Uno project that detects birds near a monitored spot using an infrared (IR) sensor and instantly sounds a buzzer to alert the user. Built into a small cardboard birdhouse with a feeding tray, it is designed for bird monitoring around homes and gardens.

> **Design Thinking Idea Lab Project 2026** · Department of Artificial Intelligence and Data Science

![Hardware prototype: a cardboard birdhouse with the IR sensor, buzzer and Arduino Uno inside](images/prototype.jpeg)

---

## 📖 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [Components Required](#-components-required)
- [Circuit Connections](#-circuit-connections)
- [How It Works](#-how-it-works)
- [Getting Started](#-getting-started)
- [Usage](#-usage)
- [Configuration](#-configuration)
- [Project Structure](#-project-structure)
- [Applications](#-applications)
- [Troubleshooting](#-troubleshooting)
- [Future Enhancements](#-future-enhancements)
- [Team](#-team)
- [License](#-license)

---

## 🔎 Overview

Keeping track of bird visits to a feeder or garden normally means watching it yourself. This project automates that: an IR sensor watches the area, and whenever a bird comes within range the Arduino Uno processes the signal and activates a buzzer, giving a real-time audible alert with no manual effort.

The system is deliberately simple, using only a handful of inexpensive parts, so it is easy to build, understand, and extend.

## ✨ Features

- **Real-time detection**: the sensor is checked continuously, and the buzzer sounds as soon as something is detected.
- **Audible alert**: a buzzer notifies you immediately.
- **Startup self-check**: a short beep on power-up confirms the buzzer is wired correctly.
- **Serial monitor logging**: status and detection messages are printed at 9600 baud for easy debugging.
- **Low cost and beginner-friendly**: only four kinds of components and about 40 lines of code.
- **Compact enclosure**: fits inside a small birdhouse-style prototype.

## 🧰 Components Required

| Component | Quantity | Notes |
| --- | :---: | --- |
| Arduino Uno | 1 | Main controller |
| IR obstacle sensor module (e.g. FC-51) | 1 | Output goes **LOW** when an object is detected |
| Active buzzer | 1 | Driven directly from a digital pin |
| Jumper wires | several | For all connections |
| USB cable (Type A to B) | 1 | Power and programming |

**Software:** [Arduino IDE](https://www.arduino.cc/en/software)

## 🔌 Circuit Connections

| Component | Pin | Arduino Uno |
| --- | --- | --- |
| IR sensor | VCC | 5V |
| IR sensor | GND | GND |
| IR sensor | OUT | **Digital pin 2** |
| Buzzer | (+) positive | **Digital pin 13** |
| Buzzer | (−) negative | GND |

## ⚙️ How It Works

1. On startup, the Arduino configures pin 2 as an input and pin 13 as an output, opens the serial port at 9600 baud, and gives one short beep (100 ms).
2. In a continuous loop, it reads the IR sensor on pin 2.
3. Most IR sensor modules pull their output **LOW when an object is detected** and keep it **HIGH when the path is clear**, and the code follows this convention:
   - **LOW (detected):** the buzzer turns on, `ALARM: Object Detected!` is printed to the serial monitor, and the buzzer stays on for 200 ms so it is clearly audible.
   - **HIGH (clear):** the buzzer is turned off.
4. A short 10 ms delay between readings keeps the loop stable.

```
        ┌───────────┐   LOW    ┌──────────────────────┐
 IR  ──►│ Arduino   ├────────► │ Buzzer ON + Serial   │
Sensor  │   Uno     │          │ "ALARM" message      │
        │ (pin 2)   │   HIGH   ├──────────────────────┤
        └───────────┴────────► │ Buzzer OFF           │
                               └──────────────────────┘
```

## 🚀 Getting Started

### 1. Clone the repository

```bash
git clone https://github.com/tanusri08/ARDUINO-BASED-IR-BIRD-MOTION-DETECTION-AND-ALERT-SYSTEM.git
cd ARDUINO-BASED-IR-BIRD-MOTION-DETECTION-AND-ALERT-SYSTEM
```

### 2. Assemble the circuit

Wire the components exactly as shown in [Circuit Connections](#-circuit-connections).

### 3. Upload the code

1. Open `code.ino` in the Arduino IDE. If prompted, let it move the file into a folder of the same name.
2. Select your board: **Tools → Board → Arduino Uno**.
3. Select the correct port: **Tools → Port**.
4. Click **Upload**.

## ▶️ Usage

1. Power the Arduino through USB (or a suitable power bank for field use).
2. You will hear one short beep, which means the system is ready.
3. Open **Tools → Serial Monitor** and set the baud rate to **9600**. You should see:
   ```
   System Ready: Monitoring for objects...
   ```
4. Place the unit where birds are expected, such as near a feeder. When a bird comes within the sensor's range, the buzzer sounds and the serial monitor prints:
   ```
   ALARM: Object Detected!
   ```

## 🔧 Configuration

All settings are constants at the top of `code.ino`:

| Constant | Default | Description |
| --- | :---: | --- |
| `irPin` | `2` | Digital pin connected to the IR sensor output |
| `buzzerPin` | `13` | Digital pin connected to the buzzer |
| `detectionDelay` | `200` | How long (ms) the buzzer stays on after a detection |

Detection range and sensitivity are normally adjusted with the small potentiometer on the IR sensor module. Turn it with a screwdriver while testing.

## 📁 Project Structure

```
.
├── code.ino          # Arduino sketch
├── ABSTRACT.docx     # Project abstract
├── images/
│   └── prototype.jpeg  # Photo of the hardware prototype
└── README.md
```

## 🏡 Applications

- Bird monitoring in homes and gardens
- Bird feeders and bird care

## 🛠️ Troubleshooting

| Problem | Likely cause and fix |
| --- | --- |
| Buzzer never sounds | Check polarity (+ to pin 13, − to GND) and confirm the pin numbers match the code. Also check that the sensor has power (many modules have a power LED). |
| Buzzer sounds constantly | The sensor sensitivity is too high or it faces a nearby surface. Turn the potentiometer to reduce the range, or reposition the sensor. |
| Buzzer clicks but gives no tone | You may have a *passive* buzzer. This code is written for an **active** buzzer. A passive buzzer needs `tone()` instead of `digitalWrite()`. |
| No serial output | Make sure the Serial Monitor is set to **9600 baud** and the correct port is selected. |
| Upload fails | Check the board and port under the **Tools** menu, and try a different USB cable. |

> 💡 Pin 13 is also connected to the Uno's built-in LED, so the on-board LED will light up whenever the buzzer is triggered.

## 🔮 Future Enhancements

- Automatic feeding mechanism
- IoT-based notifications (e.g. to a phone through Wi-Fi/GSM)
- Counting and logging bird visits over time
- Solar or battery power for outdoor use

## 👩‍💻 Team

**Department of Artificial Intelligence and Data Science**, I Year / II Sem / Section A

- Vasanthapu Tanusri
- Gollakoti Moha Lakshmi Ramya
- Ulisi Mohitha Sri Sai Hasini
- Kona Kusuma Ratnaja

## 📄 License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
