#include "VoiceAssistant.h"
#include "../config/PinConfig.h"

VoiceState VoiceAssistant::_state = VoiceState::IDLE;
size_t VoiceAssistant::_recordedBytes = 0;
File VoiceAssistant::_wavFile;

bool VoiceAssistant::init() {
    _state = VoiceState::IDLE;
    return true;
}

void VoiceAssistant::writeWavHeader(File& f, uint32_t dataBytes, uint32_t sampleRate) {
    uint32_t byteRate = sampleRate * 2;
    uint16_t blockAlign = 2;
    uint32_t chunkSize = 36 + dataBytes;

    f.seek(0);
    f.write((const uint8_t*)"RIFF", 4);
    f.write((const uint8_t*)&chunkSize, 4);
    f.write((const uint8_t*)"WAVEfmt ", 8);
    uint32_t subchunk1Size = 16;
    uint16_t audioFormat = 1, numChannels = 1, bitsPerSample = 16;
    f.write((const uint8_t*)&subchunk1Size, 4);
    f.write((const uint8_t*)&audioFormat, 2);
    f.write((const uint8_t*)&numChannels, 2);
    f.write((const uint8_t*)&sampleRate, 4);
    f.write((const uint8_t*)&byteRate, 4);
    f.write((const uint8_t*)&blockAlign, 2);
    f.write((const uint8_t*)&bitsPerSample, 2);
    f.write((const uint8_t*)"data", 4);
    f.write((const uint8_t*)&dataBytes, 4);
}

bool VoiceAssistant::startCapture(const char* sdWavPath) {
    stopCapture();
    _wavFile = SD.open(sdWavPath, FILE_WRITE);
    if (!_wavFile) {
        _state = VoiceState::ERROR;
        return false;
    }
    writeWavHeader(_wavFile, 0, 16000);
    _recordedBytes = 0;
    _state = VoiceState::LISTENING;
    return true;
}

size_t VoiceAssistant::pumpCapture() {
    // Captura do microfone (I2S/ES7210) nao implementada: nenhum dado e gravado.
    // Nao gravar ruido aleatorio como se fosse audio.
    return 0;
}

void VoiceAssistant::stopCapture() {
    if (_wavFile) {
        writeWavHeader(_wavFile, _recordedBytes, 16000);
        _wavFile.close();
    }
    if (_state == VoiceState::LISTENING) {
        _state = VoiceState::IDLE;
    }
}

VoiceState VoiceAssistant::getState() { return _state; }
size_t VoiceAssistant::lastRecordedBytes() { return _recordedBytes; }
