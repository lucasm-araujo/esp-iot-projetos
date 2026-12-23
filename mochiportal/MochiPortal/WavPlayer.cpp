#include "WavPlayer.h"
#include <driver/i2s.h>
#include "AudioAssets.h"

WavPlayer::WavPlayer()
    : _enabled(true)
    , _active(false)
    , _audioData(nullptr)
    , _audioSize(0)
    , _dataOffset(0)
    , _pcmRemaining(0)
{
}

void WavPlayer::begin() {
    initI2S();
}

void WavPlayer::initI2S() {
    pinMode(I2S_SD, OUTPUT);
    digitalWrite(I2S_SD, LOW);

    i2s_config_t cfg = {};
    cfg.mode                 = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
    cfg.sample_rate          = 16000;
    cfg.bits_per_sample      = I2S_BITS_PER_SAMPLE_16BIT;
    cfg.channel_format       = I2S_CHANNEL_FMT_ONLY_LEFT;
    cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
    cfg.intr_alloc_flags     = ESP_INTR_FLAG_LEVEL1;
    cfg.dma_buf_count        = 4;
    cfg.dma_buf_len          = 256;
    cfg.use_apll             = true;
    cfg.tx_desc_auto_clear   = true;

    i2s_pin_config_t pinCfg = {};
    pinCfg.bck_io_num   = I2S_BCLK;
    pinCfg.ws_io_num    = I2S_LRC;
    pinCfg.data_out_num = I2S_DIN;
    pinCfg.data_in_num  = I2S_PIN_NO_CHANGE;

    i2s_driver_install(I2S_NUM_0, &cfg, 0, NULL);
    i2s_set_pin(I2S_NUM_0, &pinCfg);
    i2s_zero_dma_buffer(I2S_NUM_0);

    Serial.print(F("[WavPlayer] I2S OK, pins BCLK="));
    Serial.print(I2S_BCLK);
    Serial.print(F(" LRC="));
    Serial.print(I2S_LRC);
    Serial.print(F(" DIN="));
    Serial.print(I2S_DIN);
    Serial.print(F(" SD="));
    Serial.println(I2S_SD);
}

void WavPlayer::update() {
    if (!_active || !_audioData) return;

    if (_pcmRemaining == 0) {
        Serial.println(F("[WavPlayer] FIM reproducao"));
        stop();
        return;
    }

    size_t toSend = (_pcmRemaining < 256) ? _pcmRemaining : 256;

    size_t written = 0;
    esp_err_t err = i2s_write(I2S_NUM_0, _audioData + _dataOffset, toSend, &written, pdMS_TO_TICKS(2));

    if (err == ESP_OK) {
        _dataOffset += written;
        _pcmRemaining -= written;
    }
}

bool WavPlayer::isPlaying() {
    return _active;
}

void WavPlayer::setEnabled(bool enabled) {
    _enabled = enabled;
    if (!_enabled) {
        stop();
    }
}

void WavPlayer::playHappy()  { playMemory(AUDIO_happy_wav_DATA,  AUDIO_happy_wav_SIZE);  }
void WavPlayer::playSad()    { playMemory(AUDIO_sad_wav_DATA,    AUDIO_sad_wav_SIZE);    }
void WavPlayer::playPunch()  { playMemory(AUDIO_punch_wav_DATA,  AUDIO_punch_wav_SIZE);  }
void WavPlayer::playSleep()  { playMemory(AUDIO_sleep_wav_DATA,  AUDIO_sleep_wav_SIZE);  }
void WavPlayer::playWake()   { playMemory(AUDIO_wake_wav_DATA,   AUDIO_wake_wav_SIZE);   }
void WavPlayer::playClick()  { playMemory(AUDIO_click_wav_DATA,  AUDIO_click_wav_SIZE);  }

void WavPlayer::playMemory(const uint8_t* data, size_t size) {
    if (!_enabled) return;

    stop();

    _audioData = data;
    _audioSize = size;

    if (!parseMemoryWav()) {
        Serial.print(F("[WavPlayer] ERRO parse WAV, size="));
        Serial.println(size);
        _audioData = nullptr;
        return;
    }

    Serial.print(F("[WavPlayer] TOCANDO offset="));
    Serial.print(_dataOffset);
    Serial.print(F(" pcm="));
    Serial.print(_pcmRemaining);
    Serial.println(F(" bytes"));

    digitalWrite(I2S_SD, HIGH);

    _active = true;
}

bool WavPlayer::parseMemoryWav() {
    if (!_audioData || _audioSize < 44) return false;

    const uint8_t* d = _audioData;

    if (memcmp(d, "RIFF", 4) != 0) return false;
    if (memcmp(d + 8, "WAVE", 4) != 0) return false;

    size_t offset = 12;
    while (offset + 8 <= _audioSize) {

        uint32_t chunkSize = (uint32_t)d[offset + 4]
                           | ((uint32_t)d[offset + 5] << 8)
                           | ((uint32_t)d[offset + 6] << 16)
                           | ((uint32_t)d[offset + 7] << 24);

        if (memcmp(d + offset, "data", 4) == 0) {
            _dataOffset   = offset + 8;
            _pcmRemaining = chunkSize;
            return true;
        }

        offset += 8 + chunkSize;
    }

    return false;
}

void WavPlayer::stop() {
    _active = false;
    _audioData = nullptr;
    _pcmRemaining = 0;
    _dataOffset = 0;

    digitalWrite(I2S_SD, LOW);
    i2s_zero_dma_buffer(I2S_NUM_0);
}
