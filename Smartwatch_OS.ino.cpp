# 1 "C:\\Users\\DEYVID~1\\AppData\\Local\\Temp\\tmp0c_mma47"
#include <Arduino.h>
# 1 "C:/Users/DEYVID-NOT/Desktop/Smartwatch_OS_V6/Smartwatch_OS/Smartwatch_OS.ino"


#include "src/os/system.h"
#include "src/device/hal_esp32.h"

SET_LOOP_TASK_STACK_SIZE(16 * 1024);
void setup();
void loop();
#line 8 "C:/Users/DEYVID-NOT/Desktop/Smartwatch_OS_V6/Smartwatch_OS/Smartwatch_OS.ino"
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