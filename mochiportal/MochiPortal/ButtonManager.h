#ifndef BUTTON_MANAGER_H
#define BUTTON_MANAGER_H

#include <Arduino.h>
#include "Config.h"

enum ButtonEvent {
    BTN_NONE = 0,
    BTN_SINGLE_CLICK,
    BTN_DOUBLE_CLICK,
    BTN_TRIPLE_CLICK,
    BTN_LONG_PRESS,
    BTN_VERY_LONG_PRESS
};

class ButtonManager {
public:
    typedef void (*Callback)();

    ButtonManager();

    void begin();
    void update();

    bool hasEvent();
    ButtonEvent popEvent();

    void onSingleClick(Callback cb);
    void onDoubleClick(Callback cb);
    void onTripleClick(Callback cb);
    void onLongPress(Callback cb);
    void onVeryLongPress(Callback cb);

private:
    enum State {
        IDLE,
        PRESS_DEBOUNCE,
        PRESSED,
        RELEASE_DEBOUNCE,
        MULTI_CLICK_WAIT
    };

    State _state;
    uint8_t _pin;

    unsigned long _pressTime;
    unsigned long _debounceTime;
    unsigned long _multiClickStart;

    uint8_t _clickCount;
    bool _longFired;
    bool _veryLongFired;

    ButtonEvent _eventQueue[4];
    uint8_t _eventHead;
    uint8_t _eventTail;

    Callback _onSingle;
    Callback _onDouble;
    Callback _onTriple;
    Callback _onLong;
    Callback _onVeryLong;

    void pushEvent(ButtonEvent e);
    void fireCallbacks(ButtonEvent e);
    bool readPin();
};

#endif
