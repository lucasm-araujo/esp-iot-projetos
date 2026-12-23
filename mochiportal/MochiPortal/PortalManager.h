#ifndef PORTAL_MANAGER_H
#define PORTAL_MANAGER_H

#include <WebServer.h>
#include "Config.h"
#include "Types.h"
#include "DisplayManager.h"
#include "FaceManager.h"
#include "ScrollManager.h"
#include "StorageManager.h"
#include "WifiManager.h"
#include "AnimationManager.h"
#include "AudioManager.h"

class PortalManager {
public:
    PortalManager(DisplayManager& display,
                  FaceManager& face,
                  ScrollManager& scroll,
                  StorageManager& storage,
                  WifiManager& wifi,
                  MochiSettings& settings,
                  AnimationManager& animation,
                  AudioManager& audio);

    void begin();
    void handleClient();

private:
    DisplayManager& _display;
    FaceManager& _face;
    ScrollManager& _scroll;
    StorageManager& _storage;
    WifiManager& _wifi;
    MochiSettings& _settings;
    AnimationManager& _animation;
    AudioManager& _audio;

    WebServer _server;

    void setupRoutes();

    void handleRoot();
    void handleFace();
    void handleMessage();
    void handleApiState();
    void handleSettingsPage();
    void handleApiSettings();

    void handleInteractionsPage();
    void handleInteraction();
    void handleSoundsPage();
    void handleApiSounds();

    String faceTypeToString(FaceType f);
    FaceType stringToFaceType(const String& s);
    String buildStateJson();
    String buildSettingsJson();
    String buildSoundsJson();
};

#endif
