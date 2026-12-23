#ifndef CONFIG_H
#define CONFIG_H

// ==========================================
// OLED Display (SSD1306 128x64 I2C)
// ==========================================
#define OLED_SDA          8
#define OLED_SCL          9
#define OLED_ADDR         0x3C
#define OLED_WIDTH        128
#define OLED_HEIGHT       64

// ==========================================
// WiFi Access Point
// ==========================================
#define AP_SSID           "Mochi-Setup"
#define AP_PASSWORD       "12345678"
#define AP_IP_OCTET_1     192
#define AP_IP_OCTET_2     168
#define AP_IP_OCTET_3     4
#define AP_IP_OCTET_4     1
#define AP_SUBNET_1       255
#define AP_SUBNET_2       255
#define AP_SUBNET_3       255
#define AP_SUBNET_4       0

// ==========================================
// Scroll defaults
// ==========================================
#define SCROLL_SPEED_MS   40
#define SCROLL_PIXELS     2
#define SCROLL_TEXT_SIZE  2
#define SCROLL_Y_POS      24
#define SCROLL_CENTER_MAX 14

// ==========================================
// Button (GPIO0 = BOOT button on ESP32-C3 Super Mini)
// ==========================================
#define BOTAO_PIN             0
#define DEBOUNCE_MS           50
#define LONG_PRESS_MS         2000
#define VERY_LONG_PRESS_MS    5000
#define MULTI_CLICK_GAP_MS    400

// ==========================================
// Buzzer (PWM via LEDC)
// ==========================================
#define BUZZER_PIN            10
#define BUZZER_RESOLUTION     8

// ==========================================
// MAX98357A (I2S Amplifier)
// ==========================================
#define I2S_BCLK           4
#define I2S_LRC            5
#define I2S_DIN            6
#define I2S_SD             7

// ==========================================
// Preferences (NVS keys)
// ==========================================
#define NVS_NAMESPACE     "mochi"
#define KEY_MOCHI_NAME    "moName"
#define KEY_BRIGHTNESS    "moBright"
#define KEY_SCROLL_SPEED  "moScroll"
#define KEY_LAST_FACE     "moFace"
#define KEY_AUDIO_DEVICE  "moAudio"
#define KEY_SOUND_ENABLED "moSound"

// ==========================================
// Defaults
// ==========================================
#define DEFAULT_MOCHI_NAME   "Mochi"
#define DEFAULT_BRIGHTNESS   255
#define DEFAULT_SCROLL_SPEED 40
#define DEFAULT_SOUND_ENABLED true

#endif
