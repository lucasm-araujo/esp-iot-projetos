#ifndef WAV_PLAYER_H
#define WAV_PLAYER_H

#include <Arduino.h>
#include "Config.h"

class WavPlayer {
public:
    WavPlayer();

    void begin();
    void update();
    bool isPlaying();

    void playHappy();
    void playSad();
    void playPunch();
    void playSleep();
    void playWake();
    void playClick();

    void setEnabled(bool enabled);

private:
    bool _enabled;
    bool _active;

    const uint8_t* _audioData;
    size_t        _audioSize;
    size_t        _dataOffset;
    size_t        _pcmRemaining;

    void playMemory(const uint8_t* data, size_t size);
    void stop();
    void initI2S();
    bool parseMemoryWav();
};

#endif
