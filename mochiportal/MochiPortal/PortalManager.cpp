#include "PortalManager.h"
#include "HtmlPages.h"
#include <cstring>

PortalManager::PortalManager(DisplayManager& display,
                             FaceManager& face,
                             ScrollManager& scroll,
                             StorageManager& storage,
                             WifiManager& wifi,
                             MochiSettings& settings,
                             AnimationManager& animation,
                             AudioManager& audio)
    : _display(display)
    , _face(face)
    , _scroll(scroll)
    , _storage(storage)
    , _wifi(wifi)
    , _settings(settings)
    , _animation(animation)
    , _audio(audio)
    , _server(80)
{
}

void PortalManager::begin() {
    setupRoutes();
    _server.begin();
}

void PortalManager::handleClient() {
    _server.handleClient();
}

void PortalManager::setupRoutes() {
    _server.on("/",               [this]() { handleRoot();              });
    _server.on("/face",           [this]() { handleFace();              });
    _server.on("/message",        [this]() { handleMessage();           });
    _server.on("/api/state",      [this]() { handleApiState();          });
    _server.on("/settings",       [this]() { handleSettingsPage();      });
    _server.on("/api/settings",   [this]() { handleApiSettings();       });
    _server.on("/interactions",   [this]() { handleInteractionsPage();  });
    _server.on("/api/interaction",[this]() { handleInteraction();       });
    _server.on("/sounds",         [this]() { handleSoundsPage();        });
    _server.on("/api/sounds",     [this]() { handleApiSounds();         });
}

// ==========================================
// Route handlers — Core
// ==========================================

void PortalManager::handleRoot() {
    _server.send(200, "text/html", INDEX_HTML);
}

void PortalManager::handleFace() {
    if (_server.hasArg("type")) {
        String type = _server.arg("type");
        FaceType face = stringToFaceType(type);

        _face.showFace(face);
        _settings.lastFace = face;
        _storage.saveSettings(_settings);
    }
    _server.sendHeader("Location", "/");
    _server.send(302, "text/plain", "");
}

void PortalManager::handleMessage() {
    if (_server.hasArg("text")) {
        _scroll.startMessage(_server.arg("text"));
    }
    _server.sendHeader("Location", "/");
    _server.send(302, "text/plain", "");
}

void PortalManager::handleApiState() {
    _server.send(200, "application/json", buildStateJson());
}

void PortalManager::handleSettingsPage() {
    _server.send(200, "text/html", SETTINGS_HTML);
}

void PortalManager::handleApiSettings() {
    if (_server.args() > 0) {
        if (_server.hasArg("name")) {
            String n = _server.arg("name");
            strncpy(_settings.mochiName, n.c_str(), sizeof(_settings.mochiName) - 1);
            _settings.mochiName[sizeof(_settings.mochiName) - 1] = '\0';
        }
        if (_server.hasArg("brightness")) {
            _settings.brightness = _server.arg("brightness").toInt();
            _display.setBrightness(_settings.brightness);
        }
        if (_server.hasArg("scrollSpeed")) {
            _settings.scrollSpeed = _server.arg("scrollSpeed").toInt();
        }
        _storage.saveSettings(_settings);
        _server.send(200, "application/json", "{\"ok\":true}");
    } else {
        _server.send(200, "application/json", buildSettingsJson());
    }
}

// ==========================================
// Route handlers — Interactions
// ==========================================

void PortalManager::handleInteractionsPage() {
    _server.send(200, "text/html", INTERACTIONS_HTML);
}

void PortalManager::handleInteraction() {
    if (_server.hasArg("type")) {
        String type = _server.arg("type");

        if (type == "carinho") {
            _animation.play(ANIM_CARINHO);
            _audio.playHappy();
        } else if (type == "soco") {
            _animation.play(ANIM_SOCO);
            _audio.playPunch();
        } else if (type == "dormir") {
            _animation.play(ANIM_DORMIR);
            _audio.playSleep();
        } else if (type == "uwu") {
            _animation.play(ANIM_UWU);
            _audio.playHappy();
        } else if (type == "acordar") {
            _animation.play(ANIM_ACORDAR);
            _audio.playWake();
        }
    }
    _server.send(200, "application/json", "{\"ok\":true}");
}

// ==========================================
// Route handlers — Sounds
// ==========================================

void PortalManager::handleSoundsPage() {
    _server.send(200, "text/html", SOUNDS_HTML);
}

void PortalManager::handleApiSounds() {
    if (_server.args() > 0) {
        if (_server.hasArg("device")) {
            _settings.audioDevice = (AudioDeviceType)_server.arg("device").toInt();
            _audio.setDevice(_settings.audioDevice);
        }
        if (_server.hasArg("enabled")) {
            String en = _server.arg("enabled");
            _settings.soundEnabled = (en == "1" || en == "true");
            _audio.setEnabled(_settings.soundEnabled);
        }
        _storage.saveSettings(_settings);
        _server.send(200, "application/json", "{\"ok\":true}");
    } else {
        _server.send(200, "application/json", buildSoundsJson());
    }
}

// ==========================================
// Helpers
// ==========================================

String PortalManager::faceTypeToString(FaceType f) {
    switch (f) {
        case FACE_DEFAULT: return "default";
        case FACE_SMILE:   return "smile";
        case FACE_SLEEPY:  return "sleepy";
        case FACE_ANGRY:   return "angry";
        case FACE_CRYING:  return "crying";
        case FACE_UWU:     return "uwu";
        default:           return "default";
    }
}

FaceType PortalManager::stringToFaceType(const String& s) {
    if (s == "default") return FACE_DEFAULT;
    if (s == "smile")   return FACE_SMILE;
    if (s == "sleepy")  return FACE_SLEEPY;
    if (s == "angry")   return FACE_ANGRY;
    if (s == "crying")  return FACE_CRYING;
    if (s == "uwu")     return FACE_UWU;
    return FACE_DEFAULT;
}

String PortalManager::buildStateJson() {
    String json = "{";
    json += "\"face\":\"" + faceTypeToString(_face.getCurrentFace()) + "\",";
    json += "\"message\":\"" + _scroll.getMessage() + "\",";
    json += "\"ip\":\"" + _wifi.getIP().toString() + "\",";
    json += "\"uptime\":\"" + String(_wifi.getUptime()) + "s\"";
    json += "}";
    return json;
}

String PortalManager::buildSettingsJson() {
    String json = "{";
    json += "\"name\":\"" + String(_settings.mochiName) + "\",";
    json += "\"brightness\":" + String(_settings.brightness) + ",";
    json += "\"scrollSpeed\":" + String(_settings.scrollSpeed);
    json += "}";
    return json;
}

String PortalManager::buildSoundsJson() {
    String json = "{";
    json += "\"device\":" + String(_settings.audioDevice) + ",";
    json += "\"enabled\":" + String(_settings.soundEnabled ? "true" : "false");
    json += "}";
    return json;
}
