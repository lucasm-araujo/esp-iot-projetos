#include "FaceManager.h"

// ==========================================
// CATALOGO DE ROSTOS — Mochi Portal v2
// ==========================================
//
//  FACE_DEFAULT   Normal    ( -_- )  Olhos retangulares, boca neutra, bochechas
//  FACE_SMILE     Feliz     ( ^o^ )  Olhos elevados + brilho, boca aberta sorrindo
//  FACE_SLEEPY    Dormindo  ( -_- )  Olhos fechados, boca relaxada, bolhas Zzz
//  FACE_ANGRY     Bravo     ( >_< )  Sobrancelhas inclinadas, olhos estreitos
//  FACE_CRYING    Triste    ( T_T )  Lagrimas escorrendo dos olhos
//  FACE_UWU       Fofo      ( ^w^ )  Olhos triangulo, boca em W, bochechas
//
//  Uso:    Clique simples → Carinho → SMILE
//          Clique duplo   → Soco    → ANGRY → SMILE
//          Clique triplo  → UwU     → UWU
//          Clique longo   → Dormir  → SLEEPY
//          Clique 5s      → Portal  → UWU (pisca)
// ==========================================

FaceManager::FaceManager(DisplayManager& display)
    : _display(display)
    , _currentFace(FACE_UWU)
{
}

void FaceManager::showFace(FaceType face) {
    _currentFace = face;

    switch (face) {
        case FACE_DEFAULT: drawDefault(); break;
        case FACE_SMILE:   drawSmile();   break;
        case FACE_SLEEPY:  drawSleepy();  break;
        case FACE_ANGRY:   drawAngry();   break;
        case FACE_CRYING:  drawCrying();  break;
        case FACE_UWU:     drawUwU();     break;
    }
}

FaceType FaceManager::getCurrentFace() {
    return _currentFace;
}

// ==========================================
// FACE_DEFAULT — Normal expression  ( -_- )
// Olhos retangulares, boca neutra, bochechas
// ==========================================
void FaceManager::drawDefault() {
    Adafruit_SSD1306& d = _display.getDisplay();
    d.clearDisplay();

    d.fillRoundRect(22, 14, 32, 26, 8, WHITE);
    d.fillRoundRect(74, 14, 32, 26, 8, WHITE);

    d.fillCircle(40, 27, 5, BLACK);
    d.fillCircle(88, 27, 5, BLACK);

    d.drawLine(58, 46, 70, 46, WHITE);

    d.fillCircle(14, 36, 3, WHITE);
    d.fillCircle(114, 36, 3, WHITE);

    d.display();
}

// ==========================================
// FACE_SMILE — Happy mouth-open smile  ( ^o^ )
// Olhos elevados com brilho, boca aberta com lingua
// ==========================================
void FaceManager::drawSmile() {
    Adafruit_SSD1306& d = _display.getDisplay();
    d.clearDisplay();

    d.fillRoundRect(22, 6, 32, 24, 8, WHITE);
    d.fillRoundRect(74, 6, 32, 24, 8, WHITE);

    d.fillCircle(40, 17, 5, BLACK);
    d.fillCircle(88, 17, 5, BLACK);

    d.fillCircle(38, 14, 2, WHITE);
    d.fillCircle(86, 14, 2, WHITE);

    d.fillRoundRect(48, 38, 32, 16, 8, WHITE);
    d.fillRoundRect(52, 41, 24, 10, 5, BLACK);

    d.fillRoundRect(58, 47, 12, 6, 3, WHITE);

    d.fillCircle(10, 28, 4, WHITE);
    d.fillCircle(118, 28, 4, WHITE);

    d.display();
}

// ==========================================
// FACE_SLEEPY — Sleeping / idle  ( -_- )zzz
// Olhos fechados, boca relaxada, bolhas Zzz
// ==========================================
void FaceManager::drawSleepy() {
    Adafruit_SSD1306& d = _display.getDisplay();
    d.clearDisplay();

    d.drawLine(22, 28, 52, 28, WHITE);
    d.drawLine(22, 29, 52, 29, WHITE);

    d.drawLine(76, 28, 106, 28, WHITE);
    d.drawLine(76, 29, 106, 29, WHITE);

    d.drawLine(58, 48, 70, 48, WHITE);

    d.setTextSize(1);
    d.setTextColor(WHITE);
    d.setCursor(106, 6);
    d.print("z");
    d.setCursor(114, 14);
    d.print("Z");
    d.setCursor(120, 2);
    d.print("Z");

    d.display();
}

// ==========================================
// FACE_ANGRY — Angry expression  ( >_< )
// Sobrancelhas inclinadas, olhos estreitos, boca tensa
// ==========================================
void FaceManager::drawAngry() {
    Adafruit_SSD1306& d = _display.getDisplay();
    d.clearDisplay();

    d.drawLine(18, 12, 56, 24, WHITE);
    d.drawLine(19, 12, 57, 24, WHITE);

    d.drawLine(72, 24, 110, 12, WHITE);
    d.drawLine(71, 24, 109, 12, WHITE);

    d.fillRoundRect(24, 22, 26, 18, 4, WHITE);
    d.fillRoundRect(78, 22, 26, 18, 4, WHITE);

    d.fillCircle(39, 31, 4, BLACK);
    d.fillCircle(93, 31, 4, BLACK);

    d.drawLine(56, 48, 72, 48, WHITE);
    d.drawLine(57, 49, 71, 49, WHITE);

    d.display();
}

// ==========================================
// FACE_CRYING — Sad / crying  ( T_T )
// Lagrimas escorrendo dos olhos, boca pra baixo
// ==========================================
void FaceManager::drawCrying() {
    Adafruit_SSD1306& d = _display.getDisplay();
    d.clearDisplay();

    d.fillRoundRect(22, 14, 32, 26, 8, WHITE);
    d.fillRoundRect(74, 14, 32, 26, 8, WHITE);

    d.fillCircle(40, 27, 5, BLACK);
    d.fillCircle(88, 27, 5, BLACK);

    d.drawLine(34, 40, 34, 56, WHITE);
    d.drawLine(35, 40, 35, 56, WHITE);
    d.fillCircle(34, 58, 2, WHITE);

    d.drawLine(94, 40, 94, 56, WHITE);
    d.drawLine(95, 40, 95, 56, WHITE);
    d.fillCircle(94, 58, 2, WHITE);

    d.drawLine(58, 48, 70, 48, WHITE);

    d.fillCircle(14, 36, 3, WHITE);
    d.fillCircle(114, 36, 3, WHITE);

    d.display();
}

// ==========================================
// FACE_UWU — Cute cat-like  ( ^w^ )
// Olhos em A, boca W, bochechas rosadas
// ==========================================
void FaceManager::drawUwU() {
    Adafruit_SSD1306& d = _display.getDisplay();
    d.clearDisplay();

    d.drawLine(20, 20, 34, 32, WHITE);
    d.drawLine(20, 21, 34, 33, WHITE);
    d.drawLine(34, 32, 48, 20, WHITE);
    d.drawLine(34, 33, 48, 21, WHITE);

    d.drawLine(80, 20, 94, 32, WHITE);
    d.drawLine(80, 21, 94, 33, WHITE);
    d.drawLine(94, 32, 108, 20, WHITE);
    d.drawLine(94, 33, 108, 21, WHITE);

    d.drawLine(52, 44, 58, 52, WHITE);
    d.drawLine(58, 52, 64, 44, WHITE);
    d.drawLine(64, 44, 70, 52, WHITE);
    d.drawLine(70, 52, 76, 44, WHITE);

    d.fillCircle(12, 34, 4, WHITE);
    d.fillCircle(116, 34, 4, WHITE);

    d.display();
}
