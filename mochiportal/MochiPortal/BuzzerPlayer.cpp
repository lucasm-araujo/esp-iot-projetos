#include "BuzzerPlayer.h"

#define NOTE_C4  262
#define NOTE_E4  330
#define NOTE_G4  392
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_E5  659
#define NOTE_G5  784
#define NOTE_C6  1047
#define NOTE_REST 0

const Note BuzzerPlayer::HAPPY_NOTES[6] = {
    { NOTE_C5, 100 },
    { NOTE_E5, 100 },
    { NOTE_G5, 100 },
    { NOTE_C6, 200 },
    { NOTE_REST, 50 },
    { 0, 0 }
};

const Note BuzzerPlayer::SAD_NOTES[5] = {
    { NOTE_G5, 200 },
    { NOTE_E5, 200 },
    { NOTE_C5, 300 },
    { NOTE_REST, 50 },
    { 0, 0 }
};

const Note BuzzerPlayer::PUNCH_NOTES[6] = {
    { 80,  40 },
    { 100, 40 },
    { 120, 40 },
    { 80,  40 },
    { NOTE_REST, 30 },
    { 0, 0 }
};

const Note BuzzerPlayer::SLEEP_NOTES[5] = {
    { NOTE_C5, 400 },
    { NOTE_B4, 400 },
    { NOTE_C5, 600 },
    { NOTE_REST, 100 },
    { 0, 0 }
};

const Note BuzzerPlayer::WAKE_NOTES[6] = {
    { NOTE_C5, 80 },
    { NOTE_E5, 80 },
    { NOTE_G5, 80 },
    { NOTE_C6, 200 },
    { NOTE_REST, 50 },
    { 0, 0 }
};

const Note BuzzerPlayer::CLICK_NOTES[3] = {
    { NOTE_C6, 60 },
    { NOTE_REST, 20 },
    { 0, 0 }
};

BuzzerPlayer::BuzzerPlayer()
    : _enabled(true)
    , _active(false)
    , _melody(nullptr)
    , _noteIndex(0)
    , _noteCount(0)
    , _noteStart(0)
{
}

void BuzzerPlayer::begin() {
    ledcAttach(BUZZER_PIN, 1000, BUZZER_RESOLUTION);
    ledcWrite(BUZZER_PIN, 0);
}

void BuzzerPlayer::update() {
    if (!_active || !_melody || !_enabled) return;

    unsigned long now = millis();
    Note current = _melody[_noteIndex];

    if (current.frequency == 0 && current.durationMs == 0) {
        stopMelody();
        return;
    }

    if (now - _noteStart >= current.durationMs) {
        _noteIndex++;

        if (_noteIndex >= _noteCount) {
            stopMelody();
            return;
        }

        current = _melody[_noteIndex];

        if (current.frequency == 0 && current.durationMs == 0) {
            stopMelody();
            return;
        }

        if (current.frequency == NOTE_REST) {
            ledcWrite(BUZZER_PIN, 0);
        } else {
            ledcWriteTone(BUZZER_PIN, current.frequency);
        }

        _noteStart = now;
    }
}

bool BuzzerPlayer::isPlaying() {
    return _active;
}

void BuzzerPlayer::setEnabled(bool enabled) {
    _enabled = enabled;
    if (!_enabled) {
        stopMelody();
    }
}

void BuzzerPlayer::playHappy() {
    playMelody(HAPPY_NOTES, sizeof(HAPPY_NOTES) / sizeof(HAPPY_NOTES[0]));
}

void BuzzerPlayer::playSad() {
    playMelody(SAD_NOTES, sizeof(SAD_NOTES) / sizeof(SAD_NOTES[0]));
}

void BuzzerPlayer::playPunch() {
    playMelody(PUNCH_NOTES, sizeof(PUNCH_NOTES) / sizeof(PUNCH_NOTES[0]));
}

void BuzzerPlayer::playSleep() {
    playMelody(SLEEP_NOTES, sizeof(SLEEP_NOTES) / sizeof(SLEEP_NOTES[0]));
}

void BuzzerPlayer::playWake() {
    playMelody(WAKE_NOTES, sizeof(WAKE_NOTES) / sizeof(WAKE_NOTES[0]));
}

void BuzzerPlayer::playClick() {
    playMelody(CLICK_NOTES, sizeof(CLICK_NOTES) / sizeof(CLICK_NOTES[0]));
}

void BuzzerPlayer::playMelody(const Note* melody, uint8_t count) {
    if (!_enabled || count == 0) return;

    stopMelody();

    _melody = melody;
    _noteCount = count;
    _noteIndex = 0;
    _active = true;
    _noteStart = millis();

    Note first = _melody[0];
    if (first.frequency == NOTE_REST || first.frequency == 0) {
        ledcWrite(BUZZER_PIN, 0);
    } else {
        ledcWriteTone(BUZZER_PIN, first.frequency);
    }
}

void BuzzerPlayer::stopMelody() {
    _active = false;
    _melody = nullptr;
    _noteIndex = 0;
    ledcWrite(BUZZER_PIN, 0);
}
