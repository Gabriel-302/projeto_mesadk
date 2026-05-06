/*
Autores: 
Projeto: 
Descrição: 
Data: 
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "WiFiManager.h"
#include "MqttManager.h"
#include "DebugManager.h"
#include <ArduinoJson.h>
#include <Adafruit_NeoPixel.h>
#include <LED.h>

const int PINO_LAMPADA = 8;
const int PINO_LED_RGB = 48;
const int QUANTIDADE_LEDS = 1;

const char TOPICO_COMANDO[]= "senai134/gabrielexpindola/esp32/comando";

Adafruit_NeoPixel ledRGB(
  QUANTIDADE_LEDS,
  PINO_LED_RGB,
  NEO_GRB + NEO_KHZ800
);

void tratarMensagemRecebida(const char* topico, const String& mensagem);
void tratarJsonComando(const String &mensagem);
void alterarCorLed(int vermelho, int verde, int azul);
void configurarLedRGB();
void alterarEstadoLampada(bool estado);

void setup() {
  configurarDebug();
  pinMode(PINO_LAMPADA, OUTPUT);
  alterarEstadoLampada(false); 
  configurarLedRGB();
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

// ================= MQTT =================

void tratarMensagemRecebida(const char* topico, const String& mensagem)
{
  debugInfo("===============================");
  debugInfo("Mensagem recebida na aplicação");
  debugInfo("===============================");
  
  if(topico == nullptr)
  {
    debugErro("Tópico MQTT inválido");
    return;
  }

  debugInfo("Tópico: " + String(topico));
  debugInfo("Mensagem: " + mensagem);

  if(strcmp(topico, TOPICO_COMANDO) == 0)
  {
    tratarJsonComando(mensagem);
    return;
  }

  debugErro("Tópico não tratado: " + String(topico));
}

// ================= LED RGB =================

void configurarLedRGB()
{
  ledRGB.begin();
  ledRGB.setBrightness(80);
  ledRGB.clear();
  ledRGB.show();

  debugInfo("LED RGB configurado no GPIO " + String(PINO_LED_RGB));
}

void alterarCorLed(int vermelho, int verde, int azul)
{
  vermelho = constrain(vermelho, 0, 255);
  verde = constrain(verde, 0, 255);
  azul = constrain(azul, 0, 255);

  ledRGB.setPixelColor(0, ledRGB.Color(vermelho, verde, azul));
  ledRGB.show();

  debugInfo("Cor aplicada no LED RGB");
}

// ================= LÂMPADA =================

void alterarEstadoLampada(bool estado)
{
  digitalWrite(PINO_LAMPADA, estado ? HIGH : LOW);
}

// ================= JSON =================

void tratarJsonComando(const String &mensagem)
{
  JsonDocument doc;

  DeserializationError erro = deserializeJson(doc, mensagem);

  if(erro)
  {
    debugErro("Erro na desserialização do JSON.");
    debugErro(erro.c_str());
    return;
  }

  if(doc["led"].is<JsonObject>())
  {
    if(doc["led"]["r"].is<int>() &&
       doc["led"]["g"].is<int>() &&
       doc["led"]["b"].is<int>())
    {
      int vermelho = doc["led"]["r"];
      int verde = doc["led"]["g"];
      int azul = doc["led"]["b"];

      alterarCorLed(vermelho, verde, azul);
    }
    else
    {
      debugErro("JSON do LED inválido.");
    }
  }

  if(doc["lampada"].is<bool>())
  {
    bool estado = doc["lampada"];
    alterarEstadoLampada(estado);
    debugInfo("Estado da lâmpada: " + String(estado ? "ON" : "OFF"));
  }
}