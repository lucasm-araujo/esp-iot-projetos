#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"

class DisplayManager {
public:
    DisplayManager();

    bool init();
    void clear();
    void display();
    void setBrightness(uint8_t value);
    uint8_t getBrightness();
    Adafruit_SSD1306& getDisplay();

private:
    Adafruit_SSD1306 _display;
    uint8_t _brightness;
};

#endif
