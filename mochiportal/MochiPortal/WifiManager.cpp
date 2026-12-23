#include "WifiManager.h"

WifiManager::WifiManager()
    : _startTime(0)
{
}

void WifiManager::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(200);

    int n = WiFi.scanNetworks();
    WiFi.scanDelete();

    WiFi.mode(WIFI_AP);
    delay(200);

    WiFi.setTxPower(WIFI_POWER_19_5dBm);

    WiFi.softAP(AP_SSID, AP_PASSWORD, 1, 0, 4);

    _startTime = millis();
}

IPAddress WifiManager::getIP() {
    return WiFi.softAPIP();
}

unsigned long WifiManager::getUptime() {
    return (millis() - _startTime) / 1000;
}
