#ifndef CONFIG_EXAMPLE_H
#define CONFIG_EXAMPLE_H

static const char* WIFI_SSID = "YOUR_WIFI_SSID";
static const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
static const char* DEVICE_AUTH_TOKEN = "CHANGE_ME_STRONG_RANDOM_TOKEN";

static const char* ALLOWED_UIDS[] = {
  "04:A1:B2:C3",
  "DE:AD:BE:EF"
};

static const size_t ALLOWED_UID_COUNT = sizeof(ALLOWED_UIDS) / sizeof(ALLOWED_UIDS[0]);
static const bool RELAY_ACTIVE_HIGH = false;
static const unsigned long UNLOCK_PULSE_MS = 1500;
static const unsigned long READ_COOLDOWN_MS = 2000;

#endif
