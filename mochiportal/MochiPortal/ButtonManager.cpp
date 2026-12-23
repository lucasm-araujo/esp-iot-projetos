#include "ButtonManager.h"

ButtonManager::ButtonManager()
    : _state(IDLE)
    , _pin(BOTAO_PIN)
    , _pressTime(0)
    , _debounceTime(0)
    , _multiClickStart(0)
    , _clickCount(0)
    , _longFired(false)
    , _veryLongFired(false)
    , _eventHead(0)
    , _eventTail(0)
    , _onSingle(nullptr)
    , _onDouble(nullptr)
    , _onTriple(nullptr)
    , _onLong(nullptr)
    , _onVeryLong(nullptr)
{
}

void ButtonManager::begin() {
    pinMode(_pin, INPUT_PULLUP);
}

void ButtonManager::update() {
    bool pinState = readPin();
    unsigned long now = millis();

    switch (_state) {

    case IDLE:
        if (!pinState) {
            _state = PRESS_DEBOUNCE;
            _debounceTime = now;
        }
        break;

    case PRESS_DEBOUNCE:
        if (now - _debounceTime >= DEBOUNCE_MS) {
            if (!readPin()) {
                _state = PRESSED;
                _pressTime = now;
                _longFired = false;
                _veryLongFired = false;
            } else {
                _state = IDLE;
            }
        }
        break;

    case PRESSED:
        if (pinState) {
            _state = RELEASE_DEBOUNCE;
            _debounceTime = now;
        } else {
            unsigned long held = now - _pressTime;
            if (held >= VERY_LONG_PRESS_MS && !_veryLongFired) {
                _veryLongFired = true;
                pushEvent(BTN_VERY_LONG_PRESS);
            } else if (held >= LONG_PRESS_MS && !_longFired) {
                _longFired = true;
                pushEvent(BTN_LONG_PRESS);
            }
        }
        break;

    case RELEASE_DEBOUNCE:
        if (now - _debounceTime >= DEBOUNCE_MS) {
            if (readPin()) {
                if (!_veryLongFired && !_longFired) {
                    _clickCount++;
                    _state = MULTI_CLICK_WAIT;
                    _multiClickStart = now;
                } else {
                    _clickCount = 0;
                    _state = IDLE;
                }
            } else {
                _state = PRESSED;
            }
        }
        break;

    case MULTI_CLICK_WAIT:
        if (!pinState) {
            _state = PRESS_DEBOUNCE;
            _debounceTime = now;
        } else if (now - _multiClickStart >= MULTI_CLICK_GAP_MS) {
            if (_clickCount == 1) {
                pushEvent(BTN_SINGLE_CLICK);
            } else if (_clickCount == 2) {
                pushEvent(BTN_DOUBLE_CLICK);
            } else if (_clickCount >= 3) {
                pushEvent(BTN_TRIPLE_CLICK);
            }
            _clickCount = 0;
            _state = IDLE;
        }
        break;
    }
}

bool ButtonManager::readPin() {
    return digitalRead(_pin) == HIGH;
}

bool ButtonManager::hasEvent() {
    return _eventHead != _eventTail;
}

ButtonEvent ButtonManager::popEvent() {
    if (_eventHead == _eventTail) return BTN_NONE;
    ButtonEvent e = _eventQueue[_eventTail];
    _eventTail = (_eventTail + 1) % 4;
    return e;
}

void ButtonManager::pushEvent(ButtonEvent e) {
    _eventQueue[_eventHead] = e;
    _eventHead = (_eventHead + 1) % 4;
    fireCallbacks(e);
}

void ButtonManager::fireCallbacks(ButtonEvent e) {
    switch (e) {
    case BTN_SINGLE_CLICK:     if (_onSingle)    _onSingle();    break;
    case BTN_DOUBLE_CLICK:     if (_onDouble)    _onDouble();    break;
    case BTN_TRIPLE_CLICK:     if (_onTriple)    _onTriple();    break;
    case BTN_LONG_PRESS:       if (_onLong)      _onLong();      break;
    case BTN_VERY_LONG_PRESS:  if (_onVeryLong)  _onVeryLong();  break;
    default: break;
    }
}

void ButtonManager::onSingleClick(Callback cb)     { _onSingle = cb; }
void ButtonManager::onDoubleClick(Callback cb)     { _onDouble = cb; }
void ButtonManager::onTripleClick(Callback cb)     { _onTriple = cb; }
void ButtonManager::onLongPress(Callback cb)       { _onLong = cb; }
void ButtonManager::onVeryLongPress(Callback cb)   { _onVeryLong = cb; }
