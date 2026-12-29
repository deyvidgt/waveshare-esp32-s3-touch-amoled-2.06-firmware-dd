#include "hal_esp32.h"
#include <Wire.h>
#include <Preferences.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include <ArduinoOTA.h>
#include <ESP_I2S.h>
#include <SD.h>
#include <SPI.h>
#include "mp3_player.h"
#include "bmp_viewer.h"
#include <NimBLEDevice.h>
#include <string>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <esp_heap_caps.h>
#include <esp_sleep.h>
#include <driver/gpio.h>
#include <time.h>
#include <Arduino_GFX_Library.h>
#define XPOWERS_CHIP_AXP2101
#include <XPowersLib.h>
#include "es8311.h"
#include "pins.h"
#include "../os/system.h"
#include "../os/weather_parse.h"

namespace {

constexpr char BLE_DEVICE_NAME[] = "Smartwatch_OS";
constexpr char BLE_SERVICE_UUID[] = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr char BLE_RX_UUID[]      = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"; // celular -> relógio
constexpr char BLE_TX_UUID[]      = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"; // relógio -> celular
constexpr size_t BLE_LINE_SIZE = 256;

class BleServerEvents : public NimBLEServerCallbacks {
 public:
  explicit BleServerEvents(const bool* enabled) : enabled_(enabled) {}
  void onConnect(NimBLEServer*, NimBLEConnInfo&) override {
    Serial.println("[BLE] Celular conectado.");
  }
  void onDisconnect(NimBLEServer*, NimBLEConnInfo&, int) override {
    Serial.println("[BLE] Celular desconectado.");
    if (enabled_ && *enabled_) NimBLEDevice::getAdvertising()->start();
  }
 private:
  const bool* enabled_;
};

class BleRxEvents : public NimBLECharacteristicCallbacks {
 public:
  explicit BleRxEvents(QueueHandle_t queue) : queue_(queue) {}
  void onWrite(NimBLECharacteristic* characteristic, NimBLEConnInfo&) override {
    if (!queue_) return;
    const std::string value = characteristic->getValue();
    char line[BLE_LINE_SIZE];
    size_t used = 0;
    bool hadNewline = false;
    for (size_t i = 0; i < value.size(); ++i) {
      const char ch = value[i];
      if (ch == '\r') continue;
      if (ch == '\n') {
        if (used) { line[used] = 0; xQueueSend(queue_, line, 0); used = 0; }
        hadNewline = true;
      } else if (used + 1 < sizeof(line)) {
        line[used++] = ch;
      }
    }
    // Muitos clientes BLE enviam uma mensagem por escrita, sem terminador de linha.
    if (used && (!hadNewline || value.back() != '\n')) {
      line[used] = 0;
      xQueueSend(queue_, line, 0);
    }
  }
 private:
  QueueHandle_t queue_;
};

constexpr uint8_t ADDR_TOUCH = 0x38, ADDR_RTC = 0x51, ADDR_IMU = 0x6B;

bool i2cRead(uint8_t dev, uint8_t reg, uint8_t* out, size_t n) {
  Wire.beginTransmission(dev);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(dev, (uint8_t)n) != n) return false;
  for (size_t i = 0; i < n; i++) out[i] = Wire.read();
  return true;
}
bool i2cWrite(uint8_t dev, uint8_t reg, const uint8_t* d, size_t n) {
  Wire.beginTransmission(dev);
  Wire.write(reg);
  Wire.write(d, n);
  return Wire.endTransmission() == 0;
}
bool i2cWrite1(uint8_t dev, uint8_t reg, uint8_t v) { return i2cWrite(dev, reg, &v, 1); }
uint8_t fromBcd(uint8_t v) { return (v >> 4) * 10 + (v & 15); }
uint8_t toBcd(uint8_t v) { return ((v / 10) << 4) | (v % 10); }

// ---------------------------------------------------------------- audio
struct Beep { uint16_t hz, ms; };
QueueHandle_t beeps;
I2SClass i2s;
extern "C" bool audioWriteStereo(const int16_t* s, size_t frames) { i2s.write((uint8_t*)s, frames * 4); return true; }
es8311_handle_t codec = nullptr;

void audioTask(void*) {
  static int16_t block[256 * 2];
  Beep b;
  for (;;) {
    if (xQueueReceive(beeps, &b, portMAX_DELAY) != pdTRUE) continue;
    digitalWrite(PIN_AMP, HIGH);
    vTaskDelay(pdMS_TO_TICKS(5));
    const int total = 16 * b.ms;
    float phase = 0, inc = 2 * PI * b.hz / 16000.0f;
    for (int done = 0; done < total; done += 256) {
      for (int i = 0; i < 256; i++) {
        int k = done + i;
        float env = k < 80 ? k / 80.0f : (total - k < 160 ? max(0, total - k) / 160.0f : 1);
        int16_t s = (int16_t)(sinf(phase) * 11000 * env);
        phase += inc;
        block[2 * i] = block[2 * i + 1] = s;
      }
      i2s.write((uint8_t*)block, sizeof(block));
    }
    if (!uxQueueMessagesWaiting(beeps)) digitalWrite(PIN_AMP, LOW);
  }
}

// ---------------------------------------------------------------- tempo (rede)
os::Weather weatherNow, weatherNext;
volatile bool weatherReady = false;
char weatherCity[32];

bool httpsGet(const String& url, String& body) {
  NetworkClientSecure client;
  // Conexão HTTPS padrão suportada pelo core ESP32 atual
  // (Nota: o servidor Open-Meteo utiliza HTTPS padrão).
  HTTPClient http;
  http.setTimeout(8000);
  if (!http.begin(client, url)) return false;
  int code = http.GET();
  if (code == 200) body = http.getString();
  http.end();
  return code == 200;
}

void weatherTask(void*) {
  os::Weather w;
  char enc[100];
  os::urlEncode(weatherCity, enc, sizeof(enc));
  String body;
  float lat = 0, lon = 0;
  bool ok = httpsGet(String("https://geocoding-api.open-meteo.com/v1/search?count=1&language=pt&name=") + enc, body) &&
            os::jsonNumbers(body.c_str(), nullptr, "\"latitude\":", &lat, 1) == 1 &&
            os::jsonNumbers(body.c_str(), nullptr, "\"longitude\":", &lon, 1) == 1;
  if (!ok) strcpy(w.error, "Cidade nao encontrada");
  else {
    String url = "https://api.open-meteo.com/v1/forecast?latitude=" + String(lat, 4) + "&longitude=" + String(lon, 4) +
                 "&current=temperature_2m,weather_code&daily=temperature_2m_max,temperature_2m_min,weather_code&timezone=auto&forecast_days=3";
    if (!httpsGet(url, body) || !os::parseForecast(body.c_str(), w)) strcpy(w.error, "Falha ao buscar o tempo");
  }
  snprintf(w.city, sizeof(w.city), "%s", weatherCity);
  weatherNext = w;
  weatherReady = true;
  vTaskDelete(nullptr);
}

// ---------------------------------------------------------------- HAL
class DeviceHal : public os::Hal {
 public:
  Arduino_DataBus* bus = nullptr;
  Arduino_CO5300* panel = nullptr;
  XPowersPMU pmu;
  Preferences prefs;
  NimBLEServer* bleServer = nullptr;
  NimBLECharacteristic* bleTx = nullptr;
  QueueHandle_t bleRxQueue = nullptr;
  bool bleInitialized = false, bleOn = false;
  bool pmuOk = false, rtcOk = false, imuOk = false, touchOk = false, audioOk = false;
  bool clockValid = false, lit = true;
  uint32_t rowHash[os::H] = {0};
  bool wifiOn = false, otaOn = false, ntpDone = false;
  int ntpTz = 99;
  char wifiText[80] = "Desligado", otaText[48] = "Desativado", ssid_[33] = "", pass_[65] = "";
  uint32_t pwrPulseUntil = 0, pmuPollAt = 0, battAt = 0;
  int battCache = -1;
  bool chargeCache = false;

  bool begin() {
    if (!psramFound()) {
      Serial.println("[ERRO] PSRAM nao encontrada. Na IDE: Tools > PSRAM > OPI PSRAM.");
      return false;
    }
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);
    pinMode(PIN_BOOT, INPUT_PULLUP);
    pinMode(PIN_VIB, OUTPUT);
    digitalWrite(PIN_VIB, LOW);

    pmuOk = pmu.begin(Wire, AXP2101_SLAVE_ADDRESS, PIN_SDA, PIN_SCL);
    if (pmuOk) {
      pmu.enableBattDetection();
      pmu.enableBattVoltageMeasure();
      pmu.enableVbusVoltageMeasure();
      pmu.enableSystemVoltageMeasure();

      pmu.setChargerConstantCurr(XPOWERS_AXP2101_CHG_CUR_500MA);
      pmu.setChargeTargetVoltage(XPOWERS_AXP2101_CHG_VOL_4V2);

      pmu.disableIRQ(XPOWERS_AXP2101_ALL_IRQ);
      pmu.clearIrqStatus();
      pmu.enableIRQ(XPOWERS_AXP2101_PKEY_SHORT_IRQ);
    }

    bus = new Arduino_ESP32QSPI(PIN_LCD_CS, PIN_LCD_SCLK, PIN_LCD_D0, PIN_LCD_D1, PIN_LCD_D2, PIN_LCD_D3);
    panel = new Arduino_CO5300(bus, PIN_LCD_RST, 0, os::W, os::H, 22, 0, 0, 0);
    if (!panel->begin()) {
      Serial.println("[ERRO] Tela CO5300 nao inicializou.");
      return false;
    }
    panel->fillScreen(0);

    pinMode(PIN_TOUCH_RST, OUTPUT);
    digitalWrite(PIN_TOUCH_RST, LOW);
    delay(20);
    digitalWrite(PIN_TOUCH_RST, HIGH);
    delay(100);
    pinMode(PIN_TOUCH_INT, INPUT_PULLUP);
    uint8_t v;
    touchOk = i2cRead(ADDR_TOUCH, 0x02, &v, 1);

    rtcOk = i2cRead(ADDR_RTC, 0x04, &v, 1);
    if (rtcOk) {
      clockValid = !(v & 0x80);
      i2cWrite1(ADDR_RTC, 0x00, 0x00);
    }

    imuOk = i2cRead(ADDR_IMU, 0x00, &v, 1) && v == 0x05;
    if (imuOk) {
      i2cWrite1(ADDR_IMU, 0x02, 0x40);
      i2cWrite1(ADDR_IMU, 0x03, 0x16);
      i2cWrite1(ADDR_IMU, 0x08, 0x01);
    }

    beginAudio();
    Serial.printf("[HW] PMIC=%d touch=%d RTC=%d IMU=%d audio=%d\n", pmuOk, touchOk, rtcOk, imuOk, audioOk);
    return true;
  }

  void beginAudio() {
    pinMode(PIN_AMP, OUTPUT);
    digitalWrite(PIN_AMP, LOW);
    i2s.setPins(PIN_I2S_BCLK, PIN_I2S_WS, PIN_I2S_DOUT, PIN_I2S_DIN, PIN_I2S_MCLK);
    if (!i2s.begin(I2S_MODE_STD, 16000, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO, I2S_STD_SLOT_BOTH)) return;
    codec = es8311_create(0, ES8311_ADDRRES_0);
    const es8311_clock_config_t clk = {.mclk_inverted = false, .sclk_inverted = false, .mclk_from_mclk_pin = true,
                                       .mclk_frequency = 16000 * 256, .sample_frequency = 16000};
    if (!codec || es8311_init(codec, &clk, ES8311_RESOLUTION_16, ES8311_RESOLUTION_16) != ESP_OK) return;
    es8311_microphone_config(codec, false);
    beeps = xQueueCreate(6, sizeof(Beep));
    xTaskCreatePinnedToCore(audioTask, "audio", 4096, nullptr, 3, nullptr, 0);
    audioOk = true;
  }

  uint32_t ms() override { return millis(); }
  uint32_t rnd() override { return esp_random(); }
  void* alloc(size_t n) override {
    void* p = heap_caps_calloc(1, n, MALLOC_CAP_SPIRAM);
    if (!p) { Serial.println("[ERRO] Sem memoria para a tela."); abort(); }
    return p;
  }

  void flush(const uint16_t* fb) override {
    bool changed[os::H / 2];
    for (int b = 0; b < os::H / 2; b++) {
      uint32_t h = 2166136261u;
      const uint32_t* p = (const uint32_t*)(fb + b * 2 * os::W);
      for (int i = 0; i < os::W; i++) h = (h ^ p[i]) * 16777619u;
      changed[b] = h != rowHash[b * 2];
      rowHash[b * 2] = h;
    }
    for (int b = 0; b < os::H / 2;) {
      if (!changed[b]) { b++; continue; }
      int e = b;
      while (e < os::H / 2 && changed[e]) e++;
      panel->draw16bitRGBBitmap(0, b * 2, (uint16_t*)(fb + b * 2 * os::W), os::W, (e - b) * 2);
      b = e;
    }
  }

  bool touch(int& x, int& y) override {
    uint8_t d[5];
    if (!touchOk || !i2cRead(ADDR_TOUCH, 0x02, d, 5)) return false;
    uint8_t n = d[0] & 0x0F;
    if (n == 0 || n > 2) return false;
    int tx_ = ((d[1] & 0x0F) << 8) | d[2], ty_ = ((d[3] & 0x0F) << 8) | d[4];
    if (tx_ >= os::W || ty_ >= os::H) return false;
    x = tx_;
    y = ty_;
    return true;
  }

  bool button() override {
    uint32_t now = millis();
    if (pmuOk && now - pmuPollAt > 60) {
      pmuPollAt = now;
      pmu.getIrqStatus();
      if (pmu.isPekeyShortPressIrq()) pwrPulseUntil = now + 80;
      pmu.clearIrqStatus();
    }
    return digitalRead(PIN_BOOT) == LOW || (int32_t)(pwrPulseUntil - now) > 0;
  }

  os::DateTime now() override {
    static os::DateTime last = {2000, 1, 1, 0, 0, 0, 6};
    static uint32_t at = 0;
    if (rtcOk && (!at || millis() - at > 200)) {
      uint8_t d[7];
      if (i2cRead(ADDR_RTC, 0x04, d, 7)) {
        last.sec = fromBcd(d[0] & 0x7F);
        last.min = fromBcd(d[1] & 0x7F);
        last.hour = fromBcd(d[2] & 0x3F);
        last.day = fromBcd(d[3] & 0x3F);
        last.wday = d[4] & 7;
        last.month = fromBcd(d[5] & 0x1F);
        last.year = 2000 + fromBcd(d[6]);
        if (last.month < 1 || last.month > 12) last.month = 1;
        if (last.day < 1) last.day = 1;
      }
      at = millis();
    }
    return last;
  }
  void setTime(const os::DateTime& t) override {
    if (!rtcOk) return;
    uint8_t d[7] = {toBcd(t.sec), toBcd(t.min), toBcd(t.hour), toBcd(t.day), (uint8_t)t.wday, toBcd(t.month), toBcd(t.year % 100)};
    if (i2cWrite(ADDR_RTC, 0x04, d, 7)) clockValid = true;
  }
  bool timeValid() override { return rtcOk && clockValid; }

  void readBattery() {
    if (battAt && millis() - battAt < 2000) return;
    battAt = millis();
    battCache = pmuOk && pmu.isBatteryConnect() ? pmu.getBatteryPercent() : -1;
    if (battCache > 100) battCache = -1;
    chargeCache = pmuOk && pmu.isCharging();
  }
  int battery() override { readBattery(); return battCache; }
  bool charging() override { readBattery(); return chargeCache; }

  bool imu(float& x, float& y, float& z) override {
    uint8_t d[6];
    if (!imuOk || !i2cRead(ADDR_IMU, 0x35, d, 6)) return false;
    float ax = (int16_t)(d[0] | d[1] << 8) * 4.0f / 32768;
    float ay = (int16_t)(d[2] | d[3] << 8) * 4.0f / 32768;
    z = (int16_t)(d[4] | d[5] << 8) * 4.0f / 32768;
    x = IMU_SIGN_X * (IMU_SWAP_XY ? ay : ax);
    y = IMU_SIGN_Y * (IMU_SWAP_XY ? ax : ay);
    return true;
  }

  void brightness(int pct) override {
    if (!panel) return;
    if (pct <= 0) {
      if (lit) { panel->setBrightness(0); panel->displayOff(); lit = false; setCpuFrequencyMhz(80); }
      return;
    }
    if (!lit) { setCpuFrequencyMhz(240); panel->displayOn(); lit = true; }
    panel->setBrightness(pct * 255 / 100);
  }

  uint32_t lastToneAt = 0;   // o sono leve nao corta um beep em andamento
  void tone(int hz, int dur) override {
    Beep b = {(uint16_t)hz, (uint16_t)dur};
    lastToneAt = millis();
    if (audioOk && !mp3Active()) xQueueSend(beeps, &b, 0);
  }
  bool idleSleep(uint32_t ms) override {
    if (ms < 5 || millis() - lastToneAt < 400) return false;
    // Toque (INT do FT3168, nivel baixo) e BOOT acordam o aparelho; o timer acorda para o IMU e o relogio.
    if (gpio_wakeup_enable((gpio_num_t)PIN_TOUCH_INT, GPIO_INTR_LOW_LEVEL) != ESP_OK) return false;
    if (gpio_wakeup_enable((gpio_num_t)PIN_BOOT, GPIO_INTR_LOW_LEVEL) != ESP_OK) { gpio_wakeup_disable((gpio_num_t)PIN_TOUCH_INT); return false; }
    esp_sleep_enable_gpio_wakeup();
    esp_sleep_enable_timer_wakeup((uint64_t)ms * 1000ULL);
    esp_light_sleep_start();
    gpio_wakeup_disable((gpio_num_t)PIN_TOUCH_INT);
    gpio_wakeup_disable((gpio_num_t)PIN_BOOT);
    return true;
  }
  void volume(int pct) override { if (audioOk) es8311_voice_volume_set(codec, pct, nullptr); }
  // ---- cartao SD e MP3
  bool mediaMount() override { return mp3Begin(); }
  int mediaList(char* out, size_t n) override { return mp3List(out, n); }
  bool mediaPlay(const char* path) override { return mp3Play(path); }
  void mediaPause(bool on) override { mp3Pause(on); }
  void mediaStop() override { mp3Stop(); }
  bool mediaActive() override { return mp3Active(); }
  bool mediaPaused() override { return mp3Paused(); }
  int imageList(char* out, size_t n) override { return bmpList(out, n); }
  bool imageDraw(const char* path, uint16_t* fb, int fw, int fh) override { return bmpDraw(path, fb, fw, fh); }

  // ---- varredura I2C (Wire ja iniciado em begin)
  int i2cScan(uint8_t* out, int max) override {
    int found = 0;
    for (uint8_t a = 0x03; a <= 0x77 && found < max; a++) {
      Wire.beginTransmission(a);
      if (Wire.endTransmission() == 0) out[found++] = a;
    }
    return found;
  }

  void vibrate(int ms) override {
    digitalWrite(PIN_VIB, HIGH);
    delay(ms);
    digitalWrite(PIN_VIB, LOW);
  }

  bool load(const char* key, void* data, size_t n) override {
    prefs.begin("swos5", true);
    bool ok = prefs.getBytesLength(key) == n && prefs.getBytes(key, data, n) == n;
    prefs.end();
    return ok;
  }
  void save(const char* key, const void* data, size_t n) override {
    prefs.begin("swos5", false);
    prefs.putBytes(key, data, n);
    prefs.end();
  }

  // ---- Wi-Fi
  void wifi(bool on, const char* ssid, const char* pass) override {
    bool same = on == wifiOn && !strcmp(ssid, ssid_) && !strcmp(pass, pass_);
    if (same) return;
    snprintf(ssid_, sizeof(ssid_), "%s", ssid);
    snprintf(pass_, sizeof(pass_), "%s", pass);
    wifiOn = on;
    ntpDone = false;
    if (!on) {
      if (otaOn) ota(false, "");
      WiFi.disconnect(true);
      WiFi.mode(WIFI_OFF);
      return;
    }
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.disconnect();
    if (ssid_[0]) WiFi.begin(ssid_, pass_);
  }
  bool wifiConnected() override { return wifiOn && WiFi.status() == WL_CONNECTED; }
  const char* wifiInfo() override {
    if (!wifiOn) strcpy(wifiText, "Desligado");
    else if (wifiConnected()) snprintf(wifiText, sizeof(wifiText), "%s  %s", ssid_, WiFi.localIP().toString().c_str());
    else if (ssid_[0]) snprintf(wifiText, sizeof(wifiText), "Conectando a %s...", ssid_);
    else strcpy(wifiText, "Nenhuma rede escolhida");
    return wifiText;
  }
  void wifiScan() override {
    WiFi.mode(WIFI_STA);
    if (WiFi.status() != WL_CONNECTED) WiFi.disconnect();
    WiFi.scanDelete();
    WiFi.scanNetworks(true);
  }
  int wifiResults(os::WifiNet* out, int max) override {
    int n = WiFi.scanComplete();
    if (n == WIFI_SCAN_RUNNING) return -1;
    if (n < 0) n = 0;
    int k = 0;
    for (int i = 0; i < n && k < max; i++) {
      if (!WiFi.SSID(i).length()) continue;
      snprintf(out[k].ssid, sizeof(out[k].ssid), "%s", WiFi.SSID(i).c_str());
      out[k].rssi = WiFi.RSSI(i);
      out[k].locked = WiFi.encryptionType(i) != WIFI_AUTH_OPEN;
      k++;
    }
    WiFi.scanDelete();
    if (wifiOn && ssid_[0] && WiFi.status() != WL_CONNECTED) WiFi.begin(ssid_, pass_);
    if (!wifiOn) WiFi.mode(WIFI_OFF);
    return k;
  }

  void requestWeather(const char* city) override {
    if (weatherNow.busy || !wifiConnected()) return;
    weatherNow.busy = true;
    weatherNow.error[0] = 0;
    snprintf(weatherCity, sizeof(weatherCity), "%s", city);
    if (xTaskCreate(weatherTask, "tempo", 10240, nullptr, 1, nullptr) != pdPASS) {
      weatherNow.busy = false;
      strcpy(weatherNow.error, "Sem memoria");
    }
  }
  const os::Weather& weather() override {
    if (weatherReady) {
      weatherReady = false;
      if (weatherNext.valid) {
        weatherNow = weatherNext;
        prefs.begin("swos5", false);
        prefs.putBytes("weather_cache", &weatherNow, sizeof(weatherNow));
        prefs.end();
      } else {
        weatherNow.busy = false;
        strcpy(weatherNow.error, weatherNext.error);
      }
    } else if (!weatherNow.valid) {
      prefs.begin("swos5", true);
      if (prefs.getBytesLength("weather_cache") == sizeof(weatherNow)) {
        prefs.getBytes("weather_cache", &weatherNow, sizeof(weatherNow));
      }
      prefs.end();
    }
    return weatherNow;
  }

  // ---- OTA
  void ota(bool on, const char* password) override {
    if (on == otaOn) return;
    if (on) {
      ArduinoOTA.setHostname("smartwatch-os5");
      ArduinoOTA.setPassword(password);
      ArduinoOTA.onStart([this]() { strcpy(otaText, "Recebendo..."); });
      ArduinoOTA.onError([this](ota_error_t e) { snprintf(otaText, sizeof(otaText), "Erro OTA %d", (int)e); });
      ArduinoOTA.begin();
      strcpy(otaText, "Aguardando envio");
    } else {
      ArduinoOTA.end();
      strcpy(otaText, "Desativado");
    }
    otaOn = on;
  }
  const char* otaStatus() override { return otaText; }

  // ---- Bluetooth LE UART (Nordic UART Service)
  bool beginBle() {
    if (bleInitialized) return true;
    if (!bleRxQueue) bleRxQueue = xQueueCreate(8, BLE_LINE_SIZE);
    if (!bleRxQueue) {
      Serial.println("[BLE] ERRO: sem memoria para fila RX.");
      return false;
    }
    NimBLEDevice::init(BLE_DEVICE_NAME);
    NimBLEDevice::setPower(9); // +9 dBm; API NimBLE-Arduino 2.x
    bleServer = NimBLEDevice::createServer();
    if (!bleServer) return false;
    bleServer->setCallbacks(new BleServerEvents(&bleOn));
    NimBLEService* service = bleServer->createService(BLE_SERVICE_UUID);
    if (!service) return false;
    NimBLECharacteristic* rx = service->createCharacteristic(
      BLE_RX_UUID, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
    bleTx = service->createCharacteristic(BLE_TX_UUID, NIMBLE_PROPERTY::NOTIFY);
    if (!rx || !bleTx) return false;
    rx->setCallbacks(new BleRxEvents(bleRxQueue));
    service->start();
    NimBLEAdvertising* advertising = NimBLEDevice::getAdvertising();
    advertising->addServiceUUID(BLE_SERVICE_UUID);
    advertising->setName(BLE_DEVICE_NAME);
    advertising->enableScanResponse(true);
    bleInitialized = true;
    Serial.println("[BLE] Servico UART inicializado (RX=0002, TX=0003).");
    return true;
  }

  void ble(bool on) override {
    if (on == bleOn && (!on || bleInitialized)) return;
    if (!on) {
      bleOn = false; // impede que o callback de desconexao reinicie o anuncio
      if (bleInitialized) {
        NimBLEDevice::getAdvertising()->stop();
        if (bleServer) {
          const auto peers = bleServer->getPeerDevices();
          for (uint16_t handle : peers) bleServer->disconnect(handle);
        }
      }
      Serial.println("[BLE] Desativado.");
      return;
    }
    if (!beginBle()) {
      bleOn = false;
      Serial.println("[BLE] ERRO: nao foi possivel iniciar o BLE.");
      return;
    }
    bleOn = NimBLEDevice::getAdvertising()->start();
    Serial.printf("[BLE] Anuncio %s. Nome: %s\n", bleOn ? "ativo" : "falhou", BLE_DEVICE_NAME);
  }

  bool bleConnected() override {
    return bleOn && bleServer && bleServer->getConnectedCount() > 0;
  }

  bool bleRead(char* out, size_t n) override {
    if (!bleOn || !bleRxQueue || !out || n < 2) return false;
    char line[BLE_LINE_SIZE];
    if (xQueueReceive(bleRxQueue, line, 0) != pdTRUE) return false;
    snprintf(out, n, "%s", line);
    return true;
  }

  void bleSend(const char* line) override {
    if (!bleConnected() || !bleTx || !line || !line[0]) return;
    bleTx->setValue(line);
    bleTx->notify();
  }

  void info(char* out, size_t n) override {
    snprintf(out, n,
             "Placa: ESP32-S3 AMOLED 2.06\nTela CO5300: 410 x 502\nTouch FT3168: %s\nRTC PCF85063: %s\n"
             "IMU QMI8658: %s\nPMIC AXP2101: %s\nAudio ES8311: %s\nBateria: %d mV (%d%%)\nCarregando: %s\nUSB Conectada: %s\nFlash: %u MB\n"
             "PSRAM livre: %u KB\nRAM livre: %u KB\nLigado ha %lu min\nMAC: %s",
             touchOk ? "OK" : "falhou", rtcOk ? "OK" : "falhou", imuOk ? "OK" : "falhou", pmuOk ? "OK" : "falhou",
             audioOk ? "OK" : "falhou", pmuOk ? (int)pmu.getBattVoltage() : 0, pmuOk ? (int)pmu.getBatteryPercent() : 0,
             pmuOk && pmu.isCharging() ? "SIM" : "NAO", pmuOk && pmu.isVbusIn() ? "SIM" : "NAO",
             (unsigned)(ESP.getFlashChipSize() >> 20),
             (unsigned)(ESP.getFreePsram() >> 10), (unsigned)(ESP.getFreeHeap() >> 10), millis() / 60000UL,
             WiFi.macAddress().c_str());
  }
  void powerOff() override {
    brightness(0);
    if (pmuOk) pmu.shutdown();
  }
  void factoryReset() override {
    prefs.begin("swos5", false);
    prefs.clear();
    prefs.end();
    ESP.restart();
  }

  void service() {
    if (otaOn) ArduinoOTA.handle();
    weather();
    if (!wifiConnected()) return;

    // Atualizar clima a cada 1 hora (3600000 ms)
    static uint32_t lastWeatherUpdate = 0;
    if (millis() - lastWeatherUpdate > 3600000UL || lastWeatherUpdate == 0) {
      lastWeatherUpdate = millis();
      if (os::sys.set.city[0] != 0) {
        requestWeather(os::sys.set.city);
      }
    }

    if (ntpTz != os::sys.set.tz) { ntpTz = os::sys.set.tz; ntpDone = false; configTime(ntpTz * 3600, 0, "pool.ntp.org", "time.google.com"); }
    static uint32_t tried = 0;
    if (!ntpDone && millis() - tried > 1000) {
      tried = millis();
      time_t t = time(nullptr);
      if (t > 1750000000) {
        struct tm m;
        localtime_r(&t, &m);
        setTime({m.tm_year + 1900, m.tm_mon + 1, m.tm_mday, m.tm_hour, m.tm_min, m.tm_sec, m.tm_wday});
        ntpDone = true;
      }
    }
  }
};

DeviceHal device;

}  // namespace

os::Hal* createDeviceHal() { return device.begin() ? &device : nullptr; }
void deviceService() { mp3Loop(); device.service(); }
