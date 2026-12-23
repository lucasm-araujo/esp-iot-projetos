#include "Config.h"
#include "Types.h"
#include "DisplayManager.h"
#include "StorageManager.h"
#include "WifiManager.h"
#include "FaceManager.h"
#include "ScrollManager.h"
#include "PortalManager.h"
#include "ButtonManager.h"
#include "AnimationManager.h"
#include "AudioManager.h"
#include "BuzzerPlayer.h"
#include "WavPlayer.h"

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println();
    Serial.println(F("=== Mochi Portal v2 ==="));
    Serial.println(F("Iniciando..."));

    Serial.println(F("Criando DisplayManager..."));
    DisplayManager display;

    Serial.println(F("Carregando configuracoes..."));
    StorageManager storage;
    MochiSettings settings;
    storage.loadSettings(settings);

    Serial.print(F("Nome: "));
    Serial.println(settings.mochiName);

    Serial.println(F("Iniciando display..."));
    if (display.init()) {
        Serial.println(F("Display OLED OK"));
        display.setBrightness(settings.brightness);
    } else {
        Serial.println(F("AVISO: Display nao encontrado"));
    }

    Serial.println(F("Iniciando WiFi..."));
    WifiManager wifi;
    wifi.begin();
    Serial.print(F("WiFi AP: "));
    Serial.println(wifi.getIP());

    Serial.println(F("Criando FaceManager..."));
    FaceManager face(display);

    Serial.println(F("Criando ScrollManager..."));
    ScrollManager scroll(display, face);

    Serial.println(F("Iniciando Audio..."));
    BuzzerPlayer buzzer;
    WavPlayer wav;
    AudioManager audio(buzzer, wav, settings.audioDevice, settings.soundEnabled);
    audio.begin();
    Serial.print(F("Dispositivo de audio: "));
    Serial.println(settings.audioDevice);

    Serial.println(F("Criando AnimationManager..."));
    AnimationManager animation;
    animation.begin(face);

    Serial.println(F("Entrando em modo Dormir..."));
    animation.play(ANIM_DORMIR);

    Serial.println(F("Iniciando Portal..."));
    PortalManager portal(display, face, scroll, storage, wifi,
                         settings, animation, audio);
    portal.begin();

    Serial.println(F("Configurando botao..."));
    ButtonManager button;
    button.begin();

    Serial.println(F("PRONTO!"));
    Serial.print(F("WiFi: "));
    Serial.println(AP_SSID);
    Serial.print(F("IP: http://"));
    Serial.println(wifi.getIP());

    while (true) {
        scroll.update();
        button.update();
        animation.update();
        audio.update();
        portal.handleClient();

        if (button.hasEvent()) {
            ButtonEvent e = button.popEvent();

            if (animation.isSleeping()) {
                animation.play(ANIM_ACORDAR);
                audio.playWake();
            } else {
                switch (e) {
                    case BTN_SINGLE_CLICK:
                        animation.play(ANIM_CARINHO);
                        audio.playHappy();
                        break;
                    case BTN_DOUBLE_CLICK:
                        animation.play(ANIM_SOCO);
                        audio.playPunch();
                        break;
                    case BTN_TRIPLE_CLICK:
                        animation.play(ANIM_UWU);
                        audio.playHappy();
                        break;
                    case BTN_LONG_PRESS:
                        animation.play(ANIM_DORMIR);
                        audio.playSleep();
                        break;
                    case BTN_VERY_LONG_PRESS:
                        animation.play(ANIM_PORTAL);
                        audio.playClick();
                        break;
                }
            }
        }

        delay(1);
    }
}

void loop() {
}
