#include "StorageManager.h"
#include <cstring>

StorageManager::StorageManager() {
}

void StorageManager::loadSettings(MochiSettings& settings) {
    _prefs.begin(NVS_NAMESPACE, true);

    String name = _prefs.getString(KEY_MOCHI_NAME, DEFAULT_MOCHI_NAME);
    strncpy(settings.mochiName, name.c_str(), sizeof(settings.mochiName) - 1);
    settings.mochiName[sizeof(settings.mochiName) - 1] = '\0';

    settings.brightness   = _prefs.getUChar(KEY_BRIGHTNESS, DEFAULT_BRIGHTNESS);
    settings.scrollSpeed  = _prefs.getUChar(KEY_SCROLL_SPEED, DEFAULT_SCROLL_SPEED);
    settings.lastFace     = (FaceType)_prefs.getUChar(KEY_LAST_FACE, FACE_UWU);
    settings.audioDevice  = (AudioDeviceType)_prefs.getUChar(KEY_AUDIO_DEVICE, AUDIO_BUZZER);
    settings.soundEnabled = _prefs.getBool(KEY_SOUND_ENABLED, DEFAULT_SOUND_ENABLED);

    _prefs.end();
}

void StorageManager::saveSettings(const MochiSettings& settings) {
    _prefs.begin(NVS_NAMESPACE, false);

    _prefs.putString(KEY_MOCHI_NAME, settings.mochiName);
    _prefs.putUChar(KEY_BRIGHTNESS, settings.brightness);
    _prefs.putUChar(KEY_SCROLL_SPEED, settings.scrollSpeed);
    _prefs.putUChar(KEY_LAST_FACE, (uint8_t)settings.lastFace);
    _prefs.putUChar(KEY_AUDIO_DEVICE, (uint8_t)settings.audioDevice);
    _prefs.putBool(KEY_SOUND_ENABLED, settings.soundEnabled);

    _prefs.end();
}

void StorageManager::clearSettings() {
    _prefs.begin(NVS_NAMESPACE, false);
    _prefs.clear();
    _prefs.end();
}
