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
#include <ArduinoJson.h>
#include <Adafruit_NeoPixel.h>


const int PINO_LED_RGB = 48;
const int QUANTIDADE_LEDS = 1;

Adafruit_NeoPixel ledRGB(
  QUANTIDADE_LEDS,
  PINO_LED_RGB,
  NEO_GRB + NEO_KHZ800 // Não explicou. 
);

void tratarMensagemRecebida(const char* topico, const String& mensagem);
void tratarJsonLedRGB(const String &mensagem);
void alterarCorLed(int vermelho, int verde, int azul);
void configurarLedRGB();


void setup() {
  configurarDebug();
  configurarLedRGB(); // explicar na proxima aula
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

void configurarLedRGB()
{
  ledRGB.begin();
  ledRGB.setBrightness(80); //Colocamos a qtd do brilho para o led de 0 a 255
  ledRGB.clear();
  ledRGB.show(); // Explicar na proxima aula
}

void alterarCorLed(int vermelho, int verde, int azul)
{
}

void tratarJsonLedRGB(const String &mensagem)
{
}

