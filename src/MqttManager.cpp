#include <Arduino.h>
#include "MqttManager.h"
#include <PubSubClient.h>

//todo talvez precise ser cpp em vez de h no secrets
#include "secrets.h"
#include "WiFiManager.h"
#include <WiFiClient.h>
#include <WiFiClientSecure.h>
#include "DebugManager.h"

// ======================== Instâncias ===========================

WiFiClient wifiCliente;
WiFiClientSecure wifiClientSecure;
PubSubClient mqttClient;

CallbackMensagemMQTT callbackDaAplicacao = nullptr;

void registrarCallbackMensagem(CallbackMensagemMQTT callback)
{
    callbackDaAplicacao = callback;

    if (callbackDaAplicacao != nullptr)
    {
        debugInfo("Callback da Aplicação registrada com sucesso");
    }
    else
    {
        debugErro("Callback da Aplicação não foi registrada.");
    }
}

const char *obterTopicoPublicacao(int indiceTopico)
{
    if (indiceTopico < 0 || indiceTopico >= TOTAL_TOPICOS_PUBLICAR)
    {
        debugErro("Índice inválido para tópico de publicação: " + String(indiceTopico));
        return "";
    }
    return TOPICOS_PUBLICAR[indiceTopico];
}

const char *obterTopicoRecebimento(int indiceTopico)
{
    if (indiceTopico < 0 || indiceTopico >= TOTAL_TOPICOS_RECEBER)
    {
        debugErro("Índice inválido para tópico de recebimento: " + String(indiceTopico));
        return "";
    }
    return TOPICOS_RECEBER[indiceTopico];
}
void callbackInternoMQTT(char *topico, byte *payload, unsigned int tamanho)
{
    String mensagem = "";

    for (unsigned int i = 0; i < tamanho; i++)
    {
        mensagem += (char)payload[i];
    }

    debugInfo("===========================");
    debugInfo(" Mensagem MQTT recebida");
    debugInfo("===========================");
    debugInfo("Tópico: " + String(topico));
    debugInfo("Mensagem: " + mensagem);

    if (callbackDaAplicacao != nullptr)
        callbackDaAplicacao(topico, mensagem);

    else
        debugErro("Mensagem foi recebida porém nenhum callback da aplicação foi registrada");
}

void configurarMQTT()
{
    debugInfo("=================");
    debugInfo(" Configurando MQTT...");
    debugInfo("=================");

    if (USAR_AWS_IOT)
    {
        // TODO: IMPLEMENTAR CONEXÃO COM A AWS
    }

    else if (MQTT_USAR_TLS)
    {
        
        debugInfo("Modo selecionado: MQTT com TLS");

        if(strlen(MQTT_CERTIFICADO_CA) > 100)
        {
            debugInfo("Certificado CA do broker MQTT configurado.");
            wifiClientSecure.setCACert(MQTT_CERTIFICADO_CA);
        }

        else
        {
            debugErro("Certificado CA do MQTT não configurado. Usando setInsecure apenas para teste");
            wifiClientSecure.setInsecure();
        }
    

        mqttClient.setClient(wifiClientSecure);
        mqttClient.setServer(MQTT_BROKER, MQTT_PORTA);

        debugInfo("Broker MQTT: " + String(MQTT_BROKER));
        debugInfo("Porta MQTT: " + String(MQTT_PORTA));
    }

    mqttClient.setCallback(callbackInternoMQTT);
    debugInfo("Callback interno do MQTT configurado.");
}

void conectarMQTT()
{
    if (!wifiEstaConectado())
    {
        debugErro("MQTT não pode conectar porque o WiFi esta desconectado.");
        return;
    }

    debugInfo("==========================");
    debugInfo("Iniciando Conexão MQTT...");
    debugInfo("==========================");

    int tentativasMQTT = 0;
    const int maxTentativasMQTT = 5;

    while (!mqttClient.connected() && tentativasMQTT < maxTentativasMQTT)
    {
        debugInfo("Tentando conectar ao broker MQTT. Tentativa: " + String(tentativasMQTT));
        bool conectado = false;

        if (USAR_AWS_IOT)
        {
            // TODO: Implementar futuramente.
        }
        else
        {
            if (strlen(MQTT_USUARIO) > 0)
            {
                debugInfo("Conectando MQTT com Usuario e Senha");

                conectado = mqttClient.connect(MQTT_CLIENT_ID, MQTT_USUARIO, MQTT_SENHA);
            }
            else
            {
                debugInfo("Conectando MQTT sem Usuario e Senha");

                conectado = mqttClient.connect(MQTT_CLIENT_ID);
            }
        }
        if (conectado)
        {
            debugInfo("MQTT conectado com sucesso.");
            int totalTopicos = obterTotalTopicosRecebimento();
            debugInfo("Total de tópicos para inscrição: " + String(totalTopicos));
            for (int i = 0; i < totalTopicos; i++)
            {
                const char *topico = obterTopicoRecebimento(i);

                bool inscrito = mqttClient.subscribe(topico);

                if (inscrito)
                {
                    debugInfo("Inscrito no tópico: " + String(topico));
                }
                else
                {
                    debugErro("Falha ao se inscrever no topico: " + String(topico));
                }
            }
            // TODO: publicar uma mensagem em um topico informando que o esp foi conectado.
        }
        else
        {
            debugErro("Falha ao conectar no MQTT. Codigo de erro: " + String(mqttClient.state()));
            tentativasMQTT++;
            delay(2000);
        }
    } // Fim do While
    if (!mqttClient.connected())
    {
        debugErro("Não foi possível conectar ao broker MQTT após " + String(maxTentativasMQTT) + " tentativas");
    }
}

void garantirMQTTConectado()
{
    if (!wifiEstaConectado())
    {
        debugErro("MQTT não sera reconectado porque o WiFi esta desconectado.");
        return;
    }
    if(!mqttClient.connected())
    {
        debugErro("MQTT desconectado. Tentando reconectar...");
        conectarMQTT();
    }
}

void loopMQTT()
{
    mqttClient.loop();
}

void publicarMensagem(const char* topico, const char* mensagem)
{
    if(!mqttClient.connected())
    {
        debugErro("Não foi possível publicar. MQTT desconectado.");
        return;
    }
    bool publicado = mqttClient.publish(topico, mensagem);

    if(publicado)
    {
        debugInfo("Mensagem publicada via MQTT.");
        debugInfo("Topico: " + String(topico));
        debugInfo("Mensagem: " + String(mensagem));
    }
    else
    {
        debugErro("Falha ao publicar mensagem no tópico: " + String(topico));
    }

}

void publicarMensagemNoTopico(int indiceTopico, const char* mensagem)
{
    const char* topico = obterTopicoPublicacao(indiceTopico);
    
    if(strlen(topico) == 0)
    {
        debugErro("Não foi possível publicar. Índice de tópico inválido: " +String(indiceTopico));
        return;
    }
    publicarMensagem(topico, mensagem);
}

bool MQTTEstaConectado()
{
    return mqttClient.connected();  
}

int obterTotalTopicosRecebimento()
{
    return TOTAL_TOPICOS_RECEBER;
}