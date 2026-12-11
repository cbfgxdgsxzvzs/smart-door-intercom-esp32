# Smart Door & Intercom Access Controller (ESP32 + RC522 + Relay + Fingerbot)

IoT smart access and intercom control prototype using **ESP32** (with optional **Arduino Uno** bridge), **RC522 (13.56MHz RFID/NFC)** reader, **Relay module**, **LM2596 (12V -> 5V)** buck converter from a 12V power supply, and optional **Smart Fingerbot** mechanical push actuation.

## ESP32 Pinout
- `SCK` -> GPIO 18
- `MISO` -> GPIO 19
- `MOSI` -> GPIO 23
- `SS / SDA` -> GPIO 5
- `RST` -> GPIO 22
- `RELAY_PIN` -> GPIO 26
- `STATUS_LED` -> GPIO 2

## Quick Start
1. Copy `firmware/esp32_access_controller/config.example.h` to `config.h` and set your Wi-Fi and allowed UIDs.
2. Adjust and verify the **LM2596** output at **5.0V** with a multimeter before connecting electronics.
3. Flash `firmware/esp32_access_controller/esp32_access_controller.ino` via Arduino IDE.
