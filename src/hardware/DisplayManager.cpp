#include "DisplayManager.h"
#include "../config/PinConfig.h"
#include "../config/BoardConfig.h"
#include <Arduino.h>

DisplayManager::DisplayManager() : initialized(false), bus(nullptr), gfx(nullptr) {}

bool DisplayManager::begin() {
    Serial.println("[Display CO5300] Configurando QSPI e inicializando painel 410x502 (Padrao Waveshare)...");

    // Instanciação do barramento QSPI com a ordem de pinos exata do exemplo oficial Waveshare:
    // (CS, SCK, SIO0, SIO1, SIO2, SIO3)
    bus = new Arduino_ESP32QSPI(
        LCD_QSPI_CS,        // GPIO 12
        LCD_QSPI_SCK,       // GPIO 11
        LCD_QSPI_SIO0,      // GPIO 4
        LCD_QSPI_SIO1,      // GPIO 5
        LCD_QSPI_SIO2,      // GPIO 6
        LCD_QSPI_SIO3       // GPIO 7
    );

    // Inicialização do driver CO5300 com assinatura exata do exemplo oficial Waveshare:
    // (bus, rst, rotation, width, height, col_offset1, row_offset1, col_offset2, row_offset2)
    gfx = new Arduino_CO5300(bus, LCD_RST_PIN, 0, LCD_WIDTH, LCD_HEIGHT, 22, 0, 0, 0);

    if (!gfx->begin()) {
        Serial.println("[Display CO5300] ERRO: Falha ao inicializar o painel CO5300!");
        initialized = false;
        return false;
    }

    gfx->displayOn();
    gfx->fillScreen(0x0000); // Preto

    initialized = true;
    Serial.println("[Display CO5300] Inicializacao concluida com sucesso. Painel ATIVO.");
    return initialized;
}

void DisplayManager::testColors() {
    if (!initialized || !gfx) return;

    Serial.println("[Display CO5300] === INICIANDO TESTE VISUAL DE CORES (2s por cor) ===");

    // 1. Vermelho (0xF800)
    Serial.println(" -> Vermelho (0xF800)");
    gfx->fillScreen(0xF800);
    delay(2000);

    // 2. Verde (0x07E0)
    Serial.println(" -> Verde (0x07E0)");
    gfx->fillScreen(0x07E0);
    delay(2000);

    // 3. Azul (0x001F)
    Serial.println(" -> Azul (0x001F)");
    gfx->fillScreen(0x001F);
    delay(2000);

    // 4. Branco (0xFFFF)
    Serial.println(" -> Branco (0xFFFF)");
    gfx->fillScreen(0xFFFF);
    delay(2000);

    // 5. Preto (0x0000)
    Serial.println(" -> Preto (0x0000)");
    gfx->fillScreen(0x0000);
    delay(2000);

    Serial.println("[Display CO5300] === TESTE VISUAL CONCLUÍDO ===");
}

void DisplayManager::handler() {}

Arduino_GFX* DisplayManager::getGfx() {
    return gfx;
}
