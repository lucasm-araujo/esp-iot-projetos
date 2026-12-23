#ifndef ANIMATION_MANAGER_H
#define ANIMATION_MANAGER_H

#include <Arduino.h>
#include "Types.h"
#include "FaceManager.h"

struct AnimationFrame {
    FaceType face;
    uint16_t durationMs;
};

class AnimationManager {
public:
    AnimationManager();

    void begin(FaceManager& face);
    void play(AnimationType type);
    void update();
    bool isPlaying();
    bool isSleeping();
    void stop();

private:
    FaceManager* _face;

    bool _active;
    bool _sleeping;
    AnimationType _currentAnim;

    uint8_t _frameIndex;
    uint8_t _frameCount;
    unsigned long _frameStart;

    void loadFrames(AnimationType type);

    static const AnimationFrame CARINHO_FRAMES[2];
    static const AnimationFrame SOCO_FRAMES[4];
    static const AnimationFrame UWU_FRAMES[2];
    static const AnimationFrame DORMIR_FRAMES[1];
    static const AnimationFrame ACORDAR_FRAMES[3];
    static const AnimationFrame PORTAL_FRAMES[4];

    const AnimationFrame* _frames;
};

#endif
