// src/system/LanguageManager.cpp
#include "LanguageManager.h"

LanguageID LanguageManager::_currentLang = LanguageID::PT_BR;
Preferences LanguageManager::_prefs;

// Tabela global de traduções para Português (0), Inglês (1) e Espanhol (2)
static const char* _translations[(int)TranslationKey::COUNT_KEYS][3] = {
    // SYS_TITLE
    { "SMARTWATCH PRO", "SMARTWATCH PRO", "SMARTWATCH PRO" },
    // BOOT_INIT
    { "Inicializando sistema...", "Initializing system...", "Iniciando sistema..." },
    // WELCOME_TITLE
    { "BEM-VINDO AO SMARTWATCH PRO", "WELCOME TO SMARTWATCH PRO", "BIENVENIDO A SMARTWATCH PRO" },
    // WELCOME_PROMPT
    { "Como podemos chamar voce?", "What is your name?", "Como podemos llamarle?" },
    // BTN_CONTINUE
    { "CONTINUAR", "CONTINUE", "CONTINUAR" },
    // BTN_BACK
    { "VOLTAR", "BACK", "VOLVER" },
    // BTN_CANCEL
    { "CANCELAR", "CANCEL", "CANCELAR" },
    // BTN_OK
    { "OK", "OK", "ACEPTAR" },
    // BTN_DELETE
    { "EXCLUIR", "DELETE", "ELIMINAR" },
    // BTN_CLEAR
    { "LIMPAR", "CLEAR", "LIMPIAR" },
    // MENU_WATCHFACE
    { "Mostrador", "Watch Face", "Esfera" },
    // MENU_APPS
    { "Aplicativos", "Apps", "Aplicaciones" },
    // MENU_SETTINGS
    { "Configuracoes", "Settings", "Ajustes" },
    // MENU_NOTIF
    { "Notificacoes", "Notifications", "Notificaciones" },
    // MENU_CONTROL
    { "Central Controle", "Control Center", "Centro Control" },
    // MENU_WEATHER
    { "Previsao Tempo", "Weather", "El Tiempo" },
    // MENU_HEALTH
    { "Saude e Fitness", "Health & Fitness", "Salud y Fitness" },
    // MENU_MUSIC
    { "Musica BLE", "Music Remote", "Musica BLE" },
    // MENU_VOICE
    { "Gravador Voz", "Voice Recorder", "Grabadora Voz" },
    // MENU_SOS
    { "Emergencia SOS", "Emergency SOS", "Emergencia SOS" },
    // MENU_CALC
    { "Calculadora", "Calculator", "Calculadora" },
    // MENU_UNIT_CONV
    { "Conversor Unidades", "Unit Converter", "Conversor Unidades" },
    // MENU_FLASHLIGHT
    { "Lanterna", "Flashlight", "Linterna" },
    // MENU_GAMES
    { "Jogos", "Games", "Juegos" },
    // LABEL_BATTERY
    { "Bateria", "Battery", "Bateria" },
    // LABEL_STEPS
    { "Passos", "Steps", "Pasos" },
    // LABEL_HEART_RATE
    { "Frequencia Cardiaca", "Heart Rate", "Frecuencia Cardiaca" },
    // LABEL_CALORIES
    { "Calorias", "Calories", "Calorias" },
    // LABEL_DISTANCE
    { "Distancia", "Distance", "Distancia" },
    // LABEL_WEATHER
    { "Clima", "Weather", "Clima" },
    // LABEL_TEMP
    { "Temperatura", "Temperature", "Temperatura" },
    // LABEL_HUMIDITY
    { "Umidade", "Humidity", "Humedad" },
    // LABEL_WIND
    { "Vento", "Wind", "Viento" },
    // LABEL_SETTINGS
    { "Configuracoes", "Settings", "Ajustes" },
    // LABEL_ACCESSIBILITY
    { "Acessibilidade", "Accessibility", "Accesibilidad" },
    // LABEL_LANGUAGE
    { "Idioma / Language", "Language", "Idioma" },
    // LABEL_ABOUT
    { "Sobre", "About", "Acerca de" },
    // LABEL_SHUTDOWN
    { "Desligar", "Power Off", "Apagar" },
    // LABEL_RESTART
    { "Reiniciar", "Restart", "Reiniciar" },
    // LABEL_LOCKED
    { "TELA BLOQUEADA", "SCREEN LOCKED", "PANTALLA BLOQUEADA" },
    // LABEL_SWIPE_UNLOCK
    { "Deslize para cima para desbloquear", "Swipe up to unlock", "Desliza hacia arriba para desbloquear" },
    // LABEL_SOS_ACTIVE
    { "EMERGENCIA ATIVA", "EMERGENCY ACTIVE", "EMERGENCIA ACTIVA" },
    // LABEL_SOS_CANCEL
    { "Cancelar SOS", "Cancel SOS", "Cancelar SOS" },
    // LABEL_SAVED
    { "Salvo com sucesso", "Successfully saved", "Guardado con exito" },
    // LABEL_ERROR
    { "Erro de operacao", "Operation error", "Error de operacion" }
};

static const char* _daysOfWeek[7][3] = {
    { "DOM", "SUN", "DOM" },
    { "SEG", "MON", "LUN" },
    { "TER", "TUE", "MAR" },
    { "QUA", "WED", "MIE" },
    { "QUI", "THU", "JUE" },
    { "SEX", "FRI", "VIE" },
    { "SAB", "SAT", "SAB" }
};

static const char* _months[12][3] = {
    { "JAN", "JAN", "ENE" },
    { "FEV", "FEB", "FEB" },
    { "MAR", "MAR", "MAR" },
    { "ABR", "APR", "ABR" },
    { "MAI", "MAY", "MAY" },
    { "JUN", "JUN", "JUN" },
    { "JUL", "JUL", "JUL" },
    { "AGO", "AUG", "AGO" },
    { "SET", "SEP", "SEP" },
    { "OUT", "OCT", "OCT" },
    { "NOV", "NOV", "NOV" },
    { "DEZ", "DEC", "DIC" }
};

void LanguageManager::init() {
    _prefs.begin("i18n_settings", false);
    _currentLang = (LanguageID)_prefs.getUChar("lang", (uint8_t)LanguageID::PT_BR);
    if ((int)_currentLang >= (int)LanguageID::COUNT) {
        _currentLang = LanguageID::PT_BR;
    }
}

void LanguageManager::setLanguage(LanguageID lang) {
    if ((int)lang >= 0 && (int)lang < (int)LanguageID::COUNT) {
        _currentLang = lang;
        _prefs.putUChar("lang", (uint8_t)_currentLang);
    }
}

LanguageID LanguageManager::getLanguage() {
    return _currentLang;
}

const char* LanguageManager::get(TranslationKey key) {
    int kidx = (int)key;
    if (kidx < 0 || kidx >= (int)TranslationKey::COUNT_KEYS) {
        return "???";
    }
    int lidx = (int)_currentLang;
    if (lidx < 0 || lidx > 2) lidx = 0;

    const char* txt = _translations[kidx][lidx];
    return txt ? txt : _translations[kidx][0]; // Fallback para Português
}

const char* LanguageManager::getDayName(int dayOfWeek) {
    int idx = dayOfWeek % 7;
    if (idx < 0) idx = 0;
    int lidx = (int)_currentLang;
    if (lidx < 0 || lidx > 2) lidx = 0;
    return _daysOfWeek[idx][lidx];
}

const char* LanguageManager::getMonthName(int month) {
    int idx = (month - 1) % 12;
    if (idx < 0) idx = 0;
    int lidx = (int)_currentLang;
    if (lidx < 0 || lidx > 2) lidx = 0;
    return _months[idx][lidx];
}
