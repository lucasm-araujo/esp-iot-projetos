#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

enum FaceType {
    FACE_DEFAULT,
    FACE_SMILE,
    FACE_SLEEPY,
    FACE_ANGRY,
    FACE_CRYING,
    FACE_UWU
};

enum AnimationType {
    ANIM_NONE,
    ANIM_CARINHO,
    ANIM_SOCO,
    ANIM_UWU,
    ANIM_DORMIR,
    ANIM_ACORDAR,
    ANIM_PORTAL
};

enum AudioDeviceType {
    AUDIO_NONE = 0,
    AUDIO_BUZZER = 1,
    AUDIO_MAX98357A = 2
};

struct MochiSettings {
    char mochiName[32];
    uint8_t brightness;
    uint8_t scrollSpeed;
    FaceType lastFace;
    AudioDeviceType audioDevice;
    bool soundEnabled;
};

#endif
