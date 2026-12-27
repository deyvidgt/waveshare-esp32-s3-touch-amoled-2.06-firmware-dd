#include "WebServerService.h"
#include <WebServer.h>
#include <WiFi.h>

static WebServer server(80);
static bool serverActive = false;

void WebServerService::init() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[WebServer] Wi-Fi nao conectado. Servidor web nao iniciado.");
        return;
    }

    server.on("/", HTTP_GET, []() {
        String html = "<html lang='pt'><head><meta charset='utf-8'><title>Smartwatch Pro Dashboard</title>";
        html += "<style>body{font-family:sans-serif;background:#121216;color:#fff;padding:20px;text-align:center;}";
        html += ".card{background:#1e1e24;padding:20px;border-radius:12px;margin:10px auto;max-width:400px;box-shadow:0 4px 10px rgba(0,0,0,0.5);}</style>";
        html += "</head><body>";
        html += "<h1>Smartwatch Pro OS</h1>";
        html += "<div class='card'><h3>Status do Sistema</h3>";
        html += "<p>IP Local: " + WiFi.localIP().toString() + "</p>";
        html += "<p>WiFi RSSI: " + String(WiFi.RSSI()) + " dBm</p>";
        html += "<p>Free Heap: " + String(ESP.getFreeHeap() / 1024) + " KB</p>";
        html += "<p>PSRAM Livre: " + String(ESP.getFreePsram() / 1024 / 1024) + " MB</p>";
        html += "</div></body></html>";
        server.send(200, "text/html", html);
    });

    server.begin();
    serverActive = true;
    Serial.println("[WebServer] Servidor Web rodando na porta 80!");
}

void WebServerService::handleClient() {
    if (serverActive) {
        server.handleClient();
    }
}

bool WebServerService::isRunning() {
    return serverActive;
}

void WebServerService::stop() {
    if (serverActive) {
        server.stop();
        serverActive = false;
        Serial.println("[WebServer] Servidor parado.");
    }
}
