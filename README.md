[README.md](https://github.com/user-attachments/files/36204529/README.md)
# Smart Door & Intercom Access Controller (ESP32 + RC522 + Relay + Fingerbot)

IoT access control and intercom actuation prototype using **ESP32** (with optional **Arduino Uno** bridge), **RC522 (13.56MHz RFID/NFC)** reader, **Relay module**, **LM2596 (12V -> 5V)** buck converter from a 12V power supply, and optional **Smart Fingerbot** mechanical push actuation.

## Hardware Pinout (ESP32)
- `SCK` -> GPIO 18
- `MISO` -> GPIO 19
- `MOSI` -> GPIO 23
- `SS / SDA` -> GPIO 5
- `RST` -> GPIO 22
- `RELAY_PIN` -> GPIO 26
- `STATUS_LED` -> GPIO 2

## Quick Upload to GitHub
```bash
git init
git add .
git commit -m "feat: initial ESP32 smart door and intercom controller"
git branch -M main
git remote add origin https://github.com/<YOUR_USERNAME>/smart-door-intercom-esp32.git
git push -u origin main
```
