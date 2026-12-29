// Fronteira entre o sistema (portavel) e a placa. Implementacoes: device/hal_esp32 e sim/.
#pragma once
#include <stdint.h>
#include <stddef.h>

namespace os {

struct DateTime { int year, month, day, hour, min, sec, wday; };  // wday 0 = domingo

struct Weather {
  bool valid = false, busy = false;
  float temp = 0;
  int code = 0;
  float tmax[3] = {0}, tmin[3] = {0};
  int dcode[3] = {0};
  char city[32] = "";
  char error[48] = "";
};

struct WifiNet { char ssid[33]; int rssi; bool locked; };

struct Hal {
  virtual ~Hal() {}
  virtual uint32_t ms() = 0;
  virtual uint32_t rnd() = 0;
  virtual void* alloc(size_t n) = 0;                 // memoria grande (PSRAM)
  virtual void flush(const uint16_t* fb) = 0;
  virtual bool touch(int& x, int& y) = 0;
  virtual bool button() = 0;                         // botao lateral pressionado
  virtual DateTime now() = 0;
  virtual void setTime(const DateTime& t) = 0;
  virtual bool timeValid() { return true; }
  virtual int battery() = 0;                         // -1 = indisponivel (nunca inventar)
  virtual bool charging() = 0;
  virtual bool imu(float& ax, float& ay, float& az) = 0;  // em g
  virtual void brightness(int percent) = 0;          // 0 = tela apagada
  virtual void tone(int hz, int ms) = 0;
  virtual void volume(int percent) = 0;
  virtual bool load(const char* key, void* data, size_t n) = 0;
  virtual void save(const char* key, const void* data, size_t n) = 0;
  // Wi-Fi
  virtual void wifi(bool on, const char* ssid, const char* pass) = 0;
  virtual bool wifiConnected() = 0;
  virtual const char* wifiInfo() = 0;
  virtual void wifiScan() = 0;
  virtual int wifiResults(WifiNet* out, int max) = 0;   // -1 = procurando
  virtual void requestWeather(const char* city) = 0;
  virtual const Weather& weather() = 0;
  virtual void ota(bool on, const char* password) = 0;
  virtual const char* otaStatus() = 0;
  // Bluetooth (UART Nordic)
  virtual void ble(bool on) = 0;
  virtual bool bleConnected() = 0;
  virtual bool bleRead(char* line, size_t n) = 0;       // uma linha completa recebida
  virtual void bleSend(const char* line) = 0;
  // Sistema
  virtual void info(char* out, size_t n) = 0;           // linhas separadas por \n
  virtual void powerOff() = 0;
  virtual void factoryReset() = 0;                      // apaga somente preferencias
  // Cartao SD e MP3 (padrao: indisponivel; implementado em device/)
  virtual bool mediaMount() { return false; }
  virtual int mediaList(char* out, size_t n) { (void)out; (void)n; return -1; }  // nomes .mp3 da raiz, separados por \n; -1 = sem cartao
  virtual bool mediaPlay(const char* path) { (void)path; return false; }
  virtual void mediaPause(bool on) { (void)on; }
  virtual void mediaStop() {}
  virtual bool mediaActive() { return false; }    // reproduzindo ou pausado
  virtual bool mediaPaused() { return false; }
  virtual int imageList(char* out, size_t n) { (void)out; (void)n; return -1; }   // nomes .bmp da raiz; -1 = sem cartao
  virtual bool imageDraw(const char* path, uint16_t* fb, int fw, int fh) { (void)path; (void)fb; (void)fw; (void)fh; return false; }
  // Varredura do barramento I2C (0x03..0x77). Devolve quantidade, ou -1 se indisponivel.
  virtual int i2cScan(uint8_t* out, int max) { (void)out; (void)max; return -1; }
  virtual void vibrate(int ms) {}                       // motor de vibração
  // Sono leve por até `ms`: acorda por toque (INT do FT3168), BOOT ou timer. false = não dormiu (quem chama espera com delay).
  virtual bool idleSleep(uint32_t ms) { (void)ms; return false; }
};

}  // namespace os
