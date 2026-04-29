/*
Autor: Gabriel Expindola
Projeto: Conexão MQTT
Descrição: Conecta e interage com objetos via MQTT
Data: 29/04/2026

*/


#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "WiFiManager.h"
#include "MqttManager.h"
#include "DebugManager.h"

void tratarMensagemRecebida(const char* topico, const String& mensagem);

void setup() {
  configurarDebug();
  conectarWiFi();
  configurarMQTT();
  registrarCallbackMensagem(tratarMensagemRecebida);
  conectarMQTT();
}

void loop() {
  garantirWiFiConectado();
  garantirMQTTConectado();
  loopMQTT();
}



void tratarMensagemRecebida(const char* topico, const String& mensagem)
{

}