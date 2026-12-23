#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <Preferences.h>
#include "Config.h"
#include "Types.h"

class StorageManager {
public:
    StorageManager();

    void loadSettings(MochiSettings& settings);
    void saveSettings(const MochiSettings& settings);
    void clearSettings();

private:
    Preferences _prefs;
};

#endif
