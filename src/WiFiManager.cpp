//! WiFiManager.cpp
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include "WiFiManager.h"
#include "secrets.h"
#include "DebugManager.h"

bool wifiEstaConectado()
{
    return WiFi.status() == WL_CONNECTED;
}

void conectarWiFi()
{
    debugInfo("=======================");
    debugInfo("Iniciando conexão Wifi...");
    debugInfo("=======================");
    // Configura o ESP32 como station.
    // Ou seja, ele vai se conectar a um roteador existente.
    WiFi.mode(WIFI_STA);

    // Inicia a conexão com SSID e senha.
    WiFi.begin(WIFI_SSID, WIFI_SENHA);

    debugInfo("Conectando...");

    int tentativasWiFi = 0;
    const int maxTentativasWiFi = 30;

    // Aguarda a conexão por até 30 tentativas.
    while (WiFi.status() != WL_CONNECTED && tentativasWiFi < maxTentativasWiFi)
    {
        delay(500);
        debugInfoSemLinha(".");
        tentativasWiFi++;
    }

    debugInfoSemLinha("");

    if (WiFi.status() == WL_CONNECTED)
    {
        debugInfo("WiFi conectado com sucesso!");
        debugInfoSemLinha("Endereço IP: ");
        debugInfoSemLinha(WiFi.localIP().toString());
        debugInfoSemLinha("\n \r");
    }

    else
    {
        debugErro("Falha ao conectar no WiFi.");
        debugErro("Verifique SSID, Senha e Sinal de Rede");
    }
}

void garantirWiFiConectado()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        debugErro("WiFi desconectado. Tentando reconectar...");
        conectarWiFi();
    }
    if (WiFi.status() != WL_CONNECTED)
    {
        debugErro("Não foi possível reconectar ao WiFi.");
    }
}