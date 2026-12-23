#include "AudioManager.h"

AudioManager::AudioManager(BuzzerPlayer& buzzer, WavPlayer& wav,
                           AudioDeviceType deviceType, bool enabled)
    : _buzzer(&buzzer)
    , _wav(&wav)
    , _deviceType(deviceType)
    , _enabled(enabled)
{
}

void AudioManager::begin() {
    _buzzer->begin();
    _wav->begin();
    if (!_enabled) {
        _buzzer->setEnabled(false);
        _wav->setEnabled(false);
    }
}

void AudioManager::update() {
    if (!_enabled) return;
    _buzzer->update();
    _wav->update();
}

void AudioManager::playHappy() {
    if (!_enabled) return;
    _buzzer->playHappy();
    _wav->playHappy();
}

void AudioManager::playSad() {
    if (!_enabled) return;
    _buzzer->playSad();
    _wav->playSad();
}

void AudioManager::playPunch() {
    if (!_enabled) return;
    _buzzer->playPunch();
    _wav->playPunch();
}

void AudioManager::playSleep() {
    if (!_enabled) return;
    _buzzer->playSleep();
    _wav->playSleep();
}

void AudioManager::playWake() {
    if (!_enabled) return;
    _buzzer->playWake();
    _wav->playWake();
}

void AudioManager::playClick() {
    if (!_enabled) return;
    _buzzer->playClick();
    _wav->playClick();
}

void AudioManager::setEnabled(bool enabled) {
    _enabled = enabled;
    _buzzer->setEnabled(enabled);
    _wav->setEnabled(enabled);
}

void AudioManager::setDevice(AudioDeviceType type) {
    _deviceType = type;
}

AudioDeviceType AudioManager::getDevice() {
    return _deviceType;
}

bool AudioManager::isEnabled() {
    return _enabled;
}
