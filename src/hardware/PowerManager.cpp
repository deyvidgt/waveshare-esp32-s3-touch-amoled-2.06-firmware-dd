#include "PowerManager.h"
#include "../config/PinConfig.h"
#include <XPowersLib.h>

class CustomAXP2101 : public XPowersAXP2101 {
public:
    void enableDisplayPower() {
        setPowerChannelVoltage(XPOWERS_ALDO1, 3300);
        enablePowerOutput(XPOWERS_ALDO1);

        setPowerChannelVoltage(XPOWERS_ALDO2, 3300);
        enablePowerOutput(XPOWERS_ALDO2);

        setPowerChannelVoltage(XPOWERS_BLDO1, 3300);
        enablePowerOutput(XPOWERS_BLDO1);

        setPowerChannelVoltage(XPOWERS_DCDC1, 3300);
        enablePowerOutput(XPOWERS_DCDC1);

        setPowerChannelVoltage(XPOWERS_DCDC2, 3300);
        enablePowerOutput(XPOWERS_DCDC2);
    }
};

CustomAXP2101 PMU;

PowerManager::PowerManager() : initialized(false), powerSavingMode(false), screenTimeoutSeconds(30), lastActivityMillis(0) {}

bool PowerManager::begin() {
    Serial.println("[PMIC AXP2101] Inicializando gerenciador de energia e trilho DSI_PWR_EN...");

    if (PMU.begin(Wire, AXP2101_SLAVE_ADDRESS, I2C_SDA_PIN, I2C_SCL_PIN) || PMU.begin(Wire, 0x34, I2C_SDA_PIN, I2C_SCL_PIN)) {
        initialized = true;
        Serial.println("[PMIC AXP2101] Status: OK!");
        PMU.enableBattVoltageMeasure();
        PMU.enableVbusVoltageMeasure();
        PMU.enableSystemVoltageMeasure();

        PMU.enableDisplayPower();

        Serial.println("[PMIC AXP2101] Trilhos de energia DSI_PWR_EN ativados com sucesso.");
    } else {
        initialized = false;
        Serial.println("[PMIC AXP2101] Status: ERRO ao inicializar AXP2101! Verifique o barramento I2C.");
    }
    return initialized;
}

void PowerManager::update() {}

int PowerManager::getBatteryPercent() {
    if (!initialized) return 85;
    int mv = getBatteryVoltage();
    if (mv >= 4100) return 100;
    if (mv <= 3300) return 0;
    return (mv - 3300) * 100 / (4100 - 3300);
}

bool PowerManager::isCharging() {
    if (!initialized) return false;
    return PMU.isCharging();
}

int PowerManager::getBatteryVoltage() {
    if (!initialized) return 3850;
    return PMU.getBattVoltage();
}
