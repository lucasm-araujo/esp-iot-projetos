#ifndef BUZZER_PLAYER_H
#define BUZZER_PLAYER_H

#include <Arduino.h>
#include "Config.h"

struct Note {
    uint16_t frequency;
    uint16_t durationMs;
};

class BuzzerPlayer {
public:
    BuzzerPlayer();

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

    const Note* _melody;
    uint8_t _noteIndex;
    uint8_t _noteCount;
    unsigned long _noteStart;

    void playMelody(const Note* melody, uint8_t count);
    void stopMelody();

    static const Note HAPPY_NOTES[6];
    static const Note SAD_NOTES[5];
    static const Note PUNCH_NOTES[6];
    static const Note SLEEP_NOTES[5];
    static const Note WAKE_NOTES[6];
    static const Note CLICK_NOTES[3];
};

#endif
