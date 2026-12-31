#include <Arduino.h>
#include <WiFi.h>
#include <M5Unified.h>

#if __has_include("secrets.h")
#include "secrets.h"
#else
#error "Copy secrets.example.h to secrets.h and fill in your Wi-Fi settings."
#endif

#ifndef UPSTREAM_WIFI_SSID
#error "UPSTREAM_WIFI_SSID is missing in secrets.h"
#endif
#ifndef UPSTREAM_WIFI_PASS
#error "UPSTREAM_WIFI_PASS is missing in secrets.h"
#endif
#ifndef AP_SSID
#error "AP_SSID is missing in secrets.h"
#endif
#ifndef AP_PASS
#error "AP_PASS is missing in secrets.h"
#endif

static const IPAddress AP_IP(192, 168, 4, 1);
static const IPAddress AP_MASK(255, 255, 255, 0);
static const IPAddress AP_LEASE_START(192, 168, 4, 2);
static const IPAddress AP_DNS(8, 8, 8, 8);

static bool naptEnabled = false;
static bool apStarted = false;
static bool uiDirty = true;

static void setNapt(bool enable) {
    if (naptEnabled == enable) {
        return;
    }
    if (WiFi.AP.enableNAPT(enable)) {
        naptEnabled = enable;
        Serial.printf("NAPT %s\n", enable ? "enabled" : "disabled");
    } else {
        Serial.printf("NAPT %s failed\n", enable ? "enable" : "disable");
    }
    uiDirty = true;
}

static void onNetworkEvent(arduino_event_id_t event, arduino_event_info_t info) {
    (void)info;
    switch (event) {
        case ARDUINO_EVENT_WIFI_STA_START:
            Serial.println("STA started");
            uiDirty = true;
            break;
        case ARDUINO_EVENT_WIFI_STA_CONNECTED:
            Serial.println("STA connected");
            uiDirty = true;
            break;
        case ARDUINO_EVENT_WIFI_STA_GOT_IP:
            Serial.print("STA IP: ");
            Serial.println(WiFi.STA.localIP());
            setNapt(true);
            uiDirty = true;
            break;
        case ARDUINO_EVENT_WIFI_STA_LOST_IP:
            Serial.println("STA lost IP");
            setNapt(false);
            uiDirty = true;
            break;
        case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
            Serial.printf("STA disconnected (reason=%d)\n", int(info.wifi_sta_disconnected.reason));
            setNapt(false);
            uiDirty = true;
            break;
        case ARDUINO_EVENT_WIFI_AP_START:
            Serial.print("AP started: ");
            Serial.println(WiFi.AP.SSID());
            uiDirty = true;
            break;
        case ARDUINO_EVENT_WIFI_AP_STACONNECTED:
            Serial.println("Client joined AP");
            uiDirty = true;
            break;
        case ARDUINO_EVENT_WIFI_AP_STADISCONNECTED:
            Serial.println("Client left AP");
            uiDirty = true;
            break;
        default:
            break;
    }
}

static void drawStatus() {
    auto &display = M5.Display;
    display.startWrite();
    display.fillScreen(TFT_BLACK);
    display.setTextColor(TFT_WHITE, TFT_BLACK);
    display.setCursor(16, 16);
    display.setTextSize(4);
    display.println("Tab5 Router");
    display.setTextSize(3);
    display.println();

    if (WiFi.STA.status() == WL_CONNECTED) {
        display.setTextColor(TFT_GREEN, TFT_BLACK);
        display.println("Upstream: connected");
        display.setTextColor(TFT_WHITE, TFT_BLACK);
        display.printf("STA IP: %s\n", WiFi.STA.localIP().toString().c_str());
    } else {
        display.setTextColor(TFT_YELLOW, TFT_BLACK);
        display.println("Upstream: connecting...");
        display.setTextColor(TFT_WHITE, TFT_BLACK);
    }

    display.printf("AP: %s\n", apStarted ? AP_SSID : "(failed)");
    display.printf("AP IP: %s\n", WiFi.AP.localIP().toString().c_str());
    display.printf("Clients: %d\n", int(WiFi.AP.stationCount()));
    display.setTextColor(naptEnabled ? TFT_GREEN : TFT_YELLOW, TFT_BLACK);
    display.printf("NAPT: %s\n", naptEnabled ? "on" : "off");
    display.setTextColor(TFT_WHITE, TFT_BLACK);
    display.endWrite();
}

void setup() {
    M5.begin();
    Serial.begin(115200);
    delay(200);

    Serial.println();
    Serial.println("Tab5 Router starting");
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setTextSize(3);
    M5.Display.setCursor(16, 16);
    M5.Display.println("Tab5 Router starting...");

    Network.onEvent(onNetworkEvent);
    WiFi.persistent(false);
    WiFi.setAutoReconnect(true);

    WiFi.AP.begin();
    WiFi.AP.config(AP_IP, AP_IP, AP_MASK, AP_LEASE_START, AP_DNS);
    apStarted = WiFi.AP.create(AP_SSID, AP_PASS);
    if (!apStarted) {
        Serial.println("AP create failed");
    }
    WiFi.begin(UPSTREAM_WIFI_SSID, UPSTREAM_WIFI_PASS);
    uiDirty = true;
}

void loop() {
    static uint32_t lastDrawAt = 0;
    M5.update();
    uint32_t now = millis();
    if (uiDirty || now - lastDrawAt >= 2000) {
        drawStatus();
        uiDirty = false;
        lastDrawAt = now;
    }
    delay(20);
}
