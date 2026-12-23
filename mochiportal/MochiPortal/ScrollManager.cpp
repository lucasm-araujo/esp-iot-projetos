#include "ScrollManager.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

ScrollManager::ScrollManager(DisplayManager& display, FaceManager& face)
    : _display(display)
    , _face(face)
    , _message("")
    , _active(false)
    , _isShort(false)
    , _drawn(false)
    , _scrollX(OLED_WIDTH)
    , _lastUpdate(0)
    , _messageStart(0)
    , _speed(SCROLL_SPEED_MS)
    , _restoreFace(FACE_DEFAULT)
{
}

void ScrollManager::startMessage(const String& text) {
    if (text.length() == 0) return;

    _message = text;
    _restoreFace = _face.getCurrentFace();
    _scrollX = OLED_WIDTH;
    _active = true;
    _drawn = false;
    _messageStart = millis();
    _lastUpdate = millis();
    _isShort = (_message.length() <= SCROLL_CENTER_MAX);
}

void ScrollManager::update() {
    if (!_active) return;

    unsigned long now = millis();

    if (_isShort) {
        if (!_drawn) {
            Adafruit_SSD1306& d = _display.getDisplay();
            d.clearDisplay();
            d.setTextSize(SCROLL_TEXT_SIZE);
            d.setTextColor(WHITE);
            int textWidth = _message.length() * 12;
            int x = (OLED_WIDTH - textWidth) / 2;
            d.setCursor(x, SCROLL_Y_POS);
            d.print(_message);
            d.display();
            _drawn = true;
        }

        if (now - _messageStart > 2500) {
            _active = false;
            _face.showFace(_restoreFace);
        }
        return;
    }

    if (now - _lastUpdate < _speed) return;
    _lastUpdate = now;

    Adafruit_SSD1306& d = _display.getDisplay();
    d.clearDisplay();
    d.setTextSize(SCROLL_TEXT_SIZE);
    d.setTextColor(WHITE);
    d.setCursor(_scrollX, SCROLL_Y_POS);
    d.print(_message);
    d.display();

    _scrollX -= SCROLL_PIXELS;

    int textWidth = _message.length() * 12;
    if (_scrollX < -textWidth) {
        _active = false;
        _face.showFace(_restoreFace);
    }
}

bool ScrollManager::isActive() {
    return _active;
}

void ScrollManager::stop() {
    _active = false;
    _face.showFace(_restoreFace);
}

String ScrollManager::getMessage() {
    if (_active) return _message;
    return "";
}
