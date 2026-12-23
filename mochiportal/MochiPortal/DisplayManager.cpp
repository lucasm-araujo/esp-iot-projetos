#include "DisplayManager.h"
#include <Wire.h>

DisplayManager::DisplayManager()
    : _display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1)
    , _brightness(DEFAULT_BRIGHTNESS)
{
}

bool DisplayManager::init() {
    Wire.begin(OLED_SDA, OLED_SCL);

    if (!_display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        return false;
    }

    _display.clearDisplay();
    _display.setTextColor(WHITE);
    _display.setTextWrap(false);
    _display.display();

    setBrightness(_brightness);
    return true;
}

void DisplayManager::clear() {
    _display.clearDisplay();
}

void DisplayManager::display() {
    _display.display();
}

void DisplayManager::setBrightness(uint8_t value) {
    _brightness = value;
    _display.ssd1306_command(SSD1306_SETCONTRAST);
    _display.ssd1306_command(_brightness);
}

uint8_t DisplayManager::getBrightness() {
    return _brightness;
}

Adafruit_SSD1306& DisplayManager::getDisplay() {
    return _display;
}
