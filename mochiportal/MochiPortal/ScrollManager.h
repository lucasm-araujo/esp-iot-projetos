#ifndef SCROLL_MANAGER_H
#define SCROLL_MANAGER_H

#include <WString.h>
#include "Config.h"
#include "Types.h"
#include "DisplayManager.h"
#include "FaceManager.h"

class ScrollManager {
public:
    ScrollManager(DisplayManager& display, FaceManager& face);

    void startMessage(const String& text);
    void update();
    bool isActive();
    void stop();
    String getMessage();

private:
    DisplayManager& _display;
    FaceManager& _face;

    String _message;
    bool _active;
    bool _isShort;
    bool _drawn;

    int _scrollX;
    unsigned long _lastUpdate;
    unsigned long _messageStart;
    unsigned long _speed;

    FaceType _restoreFace;
};

#endif
