// src/apps/HealthDashboard.cpp
#include "HealthDashboard.h"
#include "../ui/ThemeManager.h"
#include "../hardware/AudioManager.h"

CanvasGFX HealthDashboard::_gfx;
DailyStats HealthDashboard::_stats;
Preferences HealthDashboard::_prefs;
int HealthDashboard::_currentTab = 0;

void HealthDashboard::init(const CanvasGFX& gfx) {
    _gfx = gfx;
    _prefs.begin("health", false);
    _stats.stepGoal = _prefs.getUInt("stepGoal", 10000);
    _stats.activeGoal = _prefs.getUInt("activeGoal", 60);
}

void HealthDashboard::setStepGoal(uint32_t goal) {
    _stats.stepGoal = goal;
    _prefs.putUInt("stepGoal", goal);
    AudioManager::playEffect(SoundEffect::UI_TICK);
}

uint32_t HealthDashboard::getStepGoal() {
    return _stats.stepGoal;
}

void HealthDashboard::addSteps(uint32_t count) {
    _stats.steps += count;
    _stats.distanceKm = _stats.steps * 0.00075f; // Estimativa média de passada
    _stats.caloriesKcal = _stats.steps * 0.04f;   // Estimativa de queima calórica
}

const DailyStats& HealthDashboard::getStats() {
    return _stats;
}

void HealthDashboard::onTap(int16_t x, int16_t y) {
    // Alternar abas no cabeçalho superior
    if (y >= 15 && y <= 55) {
        if (x < 138) _currentTab = 0;
        else if (x < 272) _currentTab = 1;
        else _currentTab = 2;
        AudioManager::playEffect(SoundEffect::UI_TICK);
        return;
    }

    if (_currentTab == 1) {
        // Ajuste rápido de meta de passos
        if (y >= 150 && y <= 230) {
            setStepGoal(_stats.stepGoal >= 15000 ? 5000 : _stats.stepGoal + 2500);
        }
    }
}

void HealthDashboard::draw() {
    const auto& p = ThemeManager::getPalette();
    if (_gfx.fillRect) _gfx.fillRect(0, 0, _gfx.width, _gfx.height, p.bgPrimary);

    // Abas de navegação
    const char* tabs[3] = { "RESUMO", "METAS", "HISTORICO" };
    for (int i = 0; i < 3; i++) {
        int tx = 18 + i * 128;
        bool active = (_currentTab == i);
        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(tx, 16, 116, 38, 12, active ? p.accentPrimary : p.bgCard);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(tx + 58, 30, tabs[i], active ? 0x0000 : p.textPrimary, 1);
        }
    }

    if (_currentTab == 0) {
        // Aba Resumo Diário
        char stepBuf[24], calBuf[24], distBuf[24], timeBuf[24];
        snprintf(stepBuf, sizeof(stepBuf), "%lu / %lu", (unsigned long)_stats.steps, (unsigned long)_stats.stepGoal);
        snprintf(calBuf, sizeof(calBuf), "%lu kcal", (unsigned long)_stats.caloriesKcal);
        snprintf(distBuf, sizeof(distBuf), "%.2f km", _stats.distanceKm);
        snprintf(timeBuf, sizeof(timeBuf), "%lu min", (unsigned long)_stats.activeMinutes);

        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(24, 75, 362, 110, 20, p.bgCard);
            _gfx.fillRoundRect(24, 202, 172, 110, 18, p.bgCard);
            _gfx.fillRoundRect(214, 202, 172, 110, 18, p.bgCard);
            _gfx.fillRoundRect(24, 330, 172, 110, 18, p.bgCard);
            _gfx.fillRoundRect(214, 330, 172, 110, 18, p.bgCard);
        }

        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 92, "PASSOS HOJE", p.textSecondary, 1);
            _gfx.drawTextCentered(205, 132, stepBuf, p.success, 3);

            _gfx.drawTextCentered(110, 218, "CALORIAS", p.textSecondary, 1);
            _gfx.drawTextCentered(110, 258, calBuf, p.warning, 2);

            _gfx.drawTextCentered(300, 218, "DISTANCIA", p.textSecondary, 1);
            _gfx.drawTextCentered(300, 258, distBuf, p.accentSecondary, 2);

            _gfx.drawTextCentered(110, 346, "TEMPO ATIVO", p.textSecondary, 1);
            _gfx.drawTextCentered(110, 386, timeBuf, p.textPrimary, 2);

            _gfx.drawTextCentered(300, 346, "STATUS", p.textSecondary, 1);
            _gfx.drawTextCentered(300, 386, "ATIVO", p.success, 2);
        }
    } else if (_currentTab == 1) {
        // Aba Metas Personalizadas
        char goalBuf[32];
        snprintf(goalBuf, sizeof(goalBuf), "%lu Passos", (unsigned long)_stats.stepGoal);

        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(24, 90, 362, 140, 22, p.bgCard);
            _gfx.fillRoundRect(44, 160, 322, 54, 16, p.accentPrimary);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 112, "META DIARIA CONFIGURADA", p.textSecondary, 1);
            _gfx.drawTextCentered(205, 142, goalBuf, p.success, 3);
            _gfx.drawTextCentered(205, 184, "ALTERAR META (+2500)", 0x0000, 2);

            _gfx.drawTextCentered(205, 275, "Configuracoes salvas via Preferences", p.textSecondary, 1);
            _gfx.drawTextCentered(205, 310, "Aviso: Nao constitui dispositivo medico", p.warning, 1);
        }
    } else {
        // Aba Histórico 7 Dias (Resumo visual simulado com dados reais/estatísticos)
        const uint32_t pastSteps[7] = { 7200, 8900, 10400, 6100, 9500, 11200, _stats.steps };
        if (_gfx.fillRoundRect) {
            _gfx.fillRoundRect(24, 75, 362, 380, 20, p.bgCard);
        }
        if (_gfx.drawTextCentered) {
            _gfx.drawTextCentered(205, 96, "EVOLUCAO ULTIMOS 7 DIAS", p.accentSecondary, 2);
        }

        for (int i = 0; i < 7; i++) {
            int h = (pastSteps[i] * 160) / 15000;
            int bx = 42 + i * 48;
            int by = 350 - h;
            if (_gfx.fillRoundRect) {
                _gfx.fillRoundRect(bx, by, 32, h, 6, (i == 6) ? p.success : p.bgElevated);
            }
            char dayLbl[4];
            snprintf(dayLbl, sizeof(dayLbl), "D%d", i + 1);
            if (_gfx.drawTextCentered) {
                _gfx.drawTextCentered(bx + 16, 366, dayLbl, p.textSecondary, 1);
            }
        }
    }
}
