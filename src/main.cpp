/*
Autor: Gabriel Expindola
Projeto: Conexão MQTT
Descrição: 
Data: 24/04/2026

*/


#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "WiFiManager.h"


void setup() {
  Serial.begin(9600);
  conectarWiFi();
}

void loop() {
  garantirWiFiConectado();
}



