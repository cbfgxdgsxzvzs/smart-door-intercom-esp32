#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>

#if __has_include("config.h")
  #include "config.h"
#else
  #include "config.example.h"
#endif

constexpr uint8_t SS_PIN = 5;
constexpr uint8_t RST_PIN = 22;
constexpr uint8_t RELAY_PIN = 26;
constexpr uint8_t STATUS_LED = 2;

MFRC522 rfid(SS_PIN, RST_PIN);

String lastUid = "";
unsigned long lastReadTime = 0;

void setRelayState(bool energized) {
  if (RELAY_ACTIVE_HIGH) {
    digitalWrite(RELAY_PIN, energized ? HIGH : LOW);
  } else {
    digitalWrite(RELAY_PIN, energized ? LOW : HIGH);
  }
}

String formatUid(const MFRC522::Uid& uid) {
  String formatted = "";
  for (byte i = 0; i < uid.size; i++) {
    if (i > 0) formatted += ":";
    if (uid.uidByte[i] < 0x10) formatted += "0";
    formatted += String(uid.uidByte[i], HEX);
  }
  formatted.toUpperCase();
  return formatted;
}

bool isUidAllowed(const String& uid) {
  for (size_t i = 0; i < ALLOWED_UID_COUNT; i++) {
    String candidate = String(ALLOWED_UIDS[i]);
    candidate.toUpperCase();
    if (uid == candidate) {
      return true;
    }
  }
  return false;
}

void triggerUnlock(const char* source) {
  Serial.printf("[ACCESS] Unlock triggered via %s for %lu ms\n", source, UNLOCK_PULSE_MS);
  digitalWrite(STATUS_LED, HIGH);
  setRelayState(true);
  delay(UNLOCK_PULSE_MS);
  setRelayState(false);
  digitalWrite(STATUS_LED, LOW);
}

void connectWiFi() {
  if (String(WIFI_SSID) == "YOUR_WIFI_SSID") {
    return;
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 15000) {
    delay(500);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  setRelayState(false);
  digitalWrite(STATUS_LED, LOW);
  SPI.begin();
  rfid.PCD_Init();
  connectWiFi();
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }

  String uid = formatUid(rfid.uid);
  unsigned long now = millis();
  if (uid == lastUid && (now - lastReadTime) < READ_COOLDOWN_MS) {
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    return;
  }

  lastUid = uid;
  lastReadTime = now;

  if (isUidAllowed(uid)) {
    triggerUnlock("RFID/NFC");
  } else {
    for (int i = 0; i < 3; i++) {
      digitalWrite(STATUS_LED, HIGH);
      delay(80);
      digitalWrite(STATUS_LED, LOW);
      delay(80);
    }
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
