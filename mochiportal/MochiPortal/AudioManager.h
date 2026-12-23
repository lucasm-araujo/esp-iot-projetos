#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <Arduino.h>
#include "Types.h"
#include "BuzzerPlayer.h"
#include "WavPlayer.h"

class AudioManager {
public:
    AudioManager(BuzzerPlayer& buzzer, WavPlayer& wav,
                 AudioDeviceType deviceType, bool enabled);

    void begin();
    void update();

    void playHappy();
    void playSad();
    void playPunch();
    void playSleep();
    void playWake();
    void playClick();

    void setEnabled(bool enabled);
    void setDevice(AudioDeviceType type);
    AudioDeviceType getDevice();
    bool isEnabled();

private:
    BuzzerPlayer* _buzzer;
    WavPlayer* _wav;

    AudioDeviceType _deviceType;
    bool _enabled;
};

#endif
