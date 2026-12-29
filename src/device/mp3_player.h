// Reproducao de MP3 a partir do cartao microSD.
// Decodificador: ESP8266Audio (lib_deps). Saida: I2S -> ES8311, 16 kHz estereo (reamostragem simples).
#pragma once
#include <stdint.h>
#include <stddef.h>

bool mp3Begin();                       // monta o SD; false se nao houver cartao
int mp3List(char* out, size_t n);      // nomes .mp3 da raiz separados por \n; -1 sem cartao
bool mp3Play(const char* path);        // ex.: "/faixa.mp3"
void mp3Pause(bool on);
void mp3Stop();
bool mp3Active();                      // reproduzindo ou pausado
bool mp3Paused();
void mp3Loop();                        // chamado a cada volta do loop (decodifica)
extern "C" bool audioWriteStereo(const int16_t* s, size_t frames);   // definido em hal_esp32.cpp
