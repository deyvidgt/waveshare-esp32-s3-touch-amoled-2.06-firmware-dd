// Smartwatch OS V5 - Waveshare ESP32-S3-Touch-AMOLED-2.06 (SKU 31957)
// Bibliotecas: "GFX Library for Arduino" e "XPowersLib". Placa: ESP32S3 Dev Module, PSRAM OPI.
#include "src/os/system.h"
#include "src/device/hal_esp32.h"

SET_LOOP_TASK_STACK_SIZE(16 * 1024);

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("Smartwatch OS V5 " OS_VERSION);
  os::Hal* hal = createDeviceHal();
  if (!hal) {
    while (true) {
      Serial.println("Falha de inicializacao (veja as mensagens acima).");
      delay(3000);
    }
  }
  os::sys.begin(hal);
}

void loop() {
  os::sys.loop();
  deviceService();
  if (!os::sys.idle()) delay(os::sys.screenOn() ? 4 : 20);
}
