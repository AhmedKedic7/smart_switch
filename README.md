# ESP32 WiFi Servo Control 🌐⚙️

This project demonstrates how to control a **servo motor (SG90)** using an **ESP32** over **WiFi** through a built-in web server.  
The web interface provides two large, centered buttons to move the servo **ON / OFF** without reloading the page (AJAX-based control).

---

## 🚀 Features

- ESP32 Web Server
- WiFi control from phone or PC
- No page reload (AJAX / fetch API)
- Large, centered control buttons
- Servo moves to a position and returns to home
- mDNS support (`esp32servo.local`)

---

## 🧰 Hardware Requirements

- ESP32 Development Board
- SG90 Servo Motor
- Breadboard
- Jumper Wires
- External 5V power source (recommended for servo)

---

## 🔌 Wiring Diagram

The wiring diagram for this project is shown below:

![Wiring Diagram](diagram.png)

### Connections:

| Servo Wire                   | ESP32                     |
| ---------------------------- | ------------------------- |
| **Red (VCC)**                | 5V (external recommended) |
| **Brown / Black (GND)**      | GND                       |
| **Yellow / Orange (Signal)** | GPIO 14                   |

⚠️ **Important:**  
If using an external power source for the servo, make sure the **GND is shared** with the ESP32.

---

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package installed
- Libraries:
  - `WiFi.h`
  - `WebServer.h`
  - `ESP32Servo.h`
  - `ESPmDNS.h`

---

## ⚙️ How It Works

1. ESP32 connects to your WiFi network
2. A web server runs on port `80`
3. Web page shows two buttons:
   - **ON** → Move servo to ON position
   - **OFF** → Move servo to OFF position
4. Servo returns to home position after 2 seconds
5. Requests are handled in the background using JavaScript `fetch()`

---

## 🌍 Accessing the Web Interface

After uploading the code, open your browser and go to:

- `http://esp32servo.local`  
  **or**
- `http://<ESP32_IP_ADDRESS>`

---

## ⚠️ Notes & Tips

- Do **NOT** power the servo directly from the ESP32 5V pin if it causes resets
- Use an external power source for stable operation
- Save Arduino files using **UTF-8 encoding** for special characters

---
