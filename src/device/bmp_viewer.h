// Galeria: lista e mostra arquivos .bmp da raiz do cartao SD. Ver bmp_viewer.cpp.
#pragma once
#include <stddef.h>
#include <stdint.h>

// Nomes .bmp da raiz separados por \n. Devolve quantidade ou -1 (sem cartao).
int bmpList(char* out, size_t n);
// Desenha o BMP centralizado (escala para caber) no framebuffer fb (fw x fh, RGB565).
// Aceita BMP 24 ou 32 bits sem compressao, com largura de ate 800 px. false = nao suportado.
bool bmpDraw(const char* path, uint16_t* fb, int fw, int fh);
