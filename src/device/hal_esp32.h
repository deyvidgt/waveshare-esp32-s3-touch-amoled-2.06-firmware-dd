// Drivers da Waveshare ESP32-S3-Touch-AMOLED-2.06 (SKU 31957).
#pragma once
#include <Arduino.h>
#include "../os/hal.h"

os::Hal* createDeviceHal();   // inicializa o hardware; nullptr se a tela ou a PSRAM falharem
void deviceService();         // chamado a cada volta do loop (OTA, NTP)
