#ifndef FACE_MANAGER_H
#define FACE_MANAGER_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Types.h"
#include "Config.h"
#include "DisplayManager.h"

class FaceManager {
public:
    FaceManager(DisplayManager& display);

    void showFace(FaceType face);
    FaceType getCurrentFace();

private:
    DisplayManager& _display;
    FaceType _currentFace;

    void drawDefault();
    void drawSmile();
    void drawSleepy();
    void drawAngry();
    void drawCrying();
    void drawUwU();
};

#endif
