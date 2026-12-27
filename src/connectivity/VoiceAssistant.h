#pragma once
#include <Arduino.h>
#include <FS.h>
#include <SD.h>

enum class VoiceState {
    IDLE,
    LISTENING,
    PROCESSING,
    SPEAKING,
    ERROR
};

class VoiceAssistant {
public:
    static bool init();
    static bool startCapture(const char* sdWavPath = "/voice_note.wav");
    static size_t pumpCapture();
    static void stopCapture();
    static VoiceState getState();
    static size_t lastRecordedBytes();

private:
    static VoiceState _state;
    static size_t _recordedBytes;
    static File _wavFile;
    static void writeWavHeader(File& f, uint32_t dataBytes, uint32_t sampleRate = 16000);
};
