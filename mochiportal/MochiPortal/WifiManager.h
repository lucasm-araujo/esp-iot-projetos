#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include "Config.h"

class WifiManager {
public:
    WifiManager();

    void begin();
    IPAddress getIP();
    unsigned long getUptime();

private:
    unsigned long _startTime;
};

#endif
