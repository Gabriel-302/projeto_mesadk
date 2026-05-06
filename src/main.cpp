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

const int PINO_LAMPADA = 8;
const int PINO_LED_RGB = 48;
const int QUANTIDADE_LEDS = 1;

const char TOPICO_COMANDO[]= "senai134/gabrielexpindola/esp32/comando";

Adafruit_NeoPixel ledRGB(
  QUANTIDADE_LEDS,
  PINO_LED_RGB,
  NEO_GRB + NEO_KHZ800 // 82, neo_khz800 e 400 afetam a velocidade
);

void tratarMensagemRecebida(const char* topico, const String& mensagem);
void tratarJsonComando(const String &mensagem);
void alterarCorLed(int vermelho, int verde, int azul);
void configurarLedRGB();




void setup() {
  configurarDebug();
  configurarLedRGB(); // begin e manda apagar
  conectarWiFi();
  configurarMQTT();
  registrarCallbackMensagem(tratarMensagemRecebida);
  conectarMQTT();
  pinMode(PINO_LAMPADA, OUTPUT);
}

void loop() {
  garantirWiFiConectado();
  garantirMQTTConectado();
  loopMQTT();
}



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

void configurarLedRGB()
{
  ledRGB.begin();
  ledRGB.setBrightness(80); //Colocamos a qtd do brilho para o led de 0 a 255
  ledRGB.clear();
  ledRGB.show(); // envia pro led
  debugInfo("LED RGB configurado no GPIO" + String(PINO_LED_RGB));
}

void alterarCorLed(int vermelho, int verde, int azul)
{
  vermelho = constrain(vermelho, 0, 255);
  verde = constrain(verde, 0, 255);
  azul = constrain(azul, 0, 255);

  ledRGB.setPixelColor(0, ledRGB.Color(vermelho, verde, azul));
  ledRGB.show();

  debugInfo("Cor aplicada no led RGB.");
  debugInfo("R: " + String(vermelho));
  debugInfo("G: " + String(verde));
  debugInfo("B: " + String(azul));
}

void alterarEstadoLampada(bool estado)
{
  if(estado == true)
  {
    digitalWrite(8, HIGH);
  }
  else
  {
    digitalWrite(8, LOW);
  }
}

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
    if(!doc["led"]["r"].is<int>() || !doc["led"]["g"].is<int>() || !doc["led"]["b"].is<int>())
    {
      debugErro("JSON incompleto/inválido.");
      return;
    }
    else
    {
      int vermelho = doc["led"]["r"].as<int>();
      int verde = doc["led"]["g"].as<int>();
      int azul = doc["led"]["b"].as<int>();

      alterarCorLed(vermelho,verde,azul);
    }
    if(doc["lampada"].is<JsonObject>())
    {
    bool estado = doc["lampada"].as<bool>();
    
    alterarEstadoLampada(estado);
    }
  }

}

