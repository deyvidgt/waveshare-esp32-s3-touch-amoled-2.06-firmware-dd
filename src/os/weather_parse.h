// Leitura das respostas do Open-Meteo (portavel, testada no simulador).
#pragma once
#include <stdlib.h>
#include <string.h>
#include "hal.h"

namespace os {

// Procura "key": apos o marcador e le ate n numeros (com ou sem colchetes).
inline int jsonNumbers(const char* json, const char* after, const char* key, float* out, int n) {
  const char* p = after ? strstr(json, after) : json;
  if (!p) return 0;
  p = strstr(p, key);
  if (!p) return 0;
  p += strlen(key);
  if (*p == '[') p++;
  int i = 0;
  while (i < n) {
    char* end;
    float v = strtof(p, &end);
    if (end == p) break;
    out[i++] = v;
    if (*end != ',') break;
    p = end + 1;
  }
  return i;
}

inline bool parseForecast(const char* json, Weather& w) {
  float t, code, mx[3], mn[3], dc[3];
  if (jsonNumbers(json, "\"current\":{", "\"temperature_2m\":", &t, 1) != 1) return false;
  if (jsonNumbers(json, "\"current\":{", "\"weather_code\":", &code, 1) != 1) return false;
  if (jsonNumbers(json, "\"daily\":{", "\"temperature_2m_max\":", mx, 3) != 3) return false;
  if (jsonNumbers(json, "\"daily\":{", "\"temperature_2m_min\":", mn, 3) != 3) return false;
  if (jsonNumbers(json, "\"daily\":{", "\"weather_code\":", dc, 3) != 3) return false;
  auto clampTemp = [](float v) { return v < -10.0f ? -10.0f : (v > 45.0f ? 45.0f : v); };
  w.temp = clampTemp(t);
  w.code = (int)code;
  for (int i = 0; i < 3; i++) {
    w.tmax[i] = clampTemp(mx[i]);
    w.tmin[i] = clampTemp(mn[i]);
    w.dcode[i] = (int)dc[i];
  }
  w.valid = true;
  return true;
}

inline void urlEncode(const char* in, char* out, size_t n) {
  static const char* H = "0123456789ABCDEF";
  size_t o = 0;
  for (; *in && o + 4 < n; in++) {
    unsigned char c = (unsigned char)*in;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-') out[o++] = c;
    else { out[o++] = '%'; out[o++] = H[c >> 4]; out[o++] = H[c & 15]; }
  }
  out[o] = 0;
}

}  // namespace os
