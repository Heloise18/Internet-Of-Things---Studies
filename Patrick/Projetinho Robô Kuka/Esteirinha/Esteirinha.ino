#include <WiFi.h>
#include <PubSubClient.h>
#include "env.h"

static const int PIN_LIGAR    = 33;
static const int PIN_DESLIGAR = 32;

static const int PIN_ACTIVE   = LOW;
static const int PIN_INACTIVE = HIGH;

WiFiClient espClient;
PubSubClient client(espClient);

uint32_t lastMqttAttemptMs = 0;

bool esteiraLigada = false;
uint32_t lastCmdMs = 0;
static const uint32_t CMD_TIMEOUT_MS = 30000;

void configWifi();
void taConectado();
bool attemptMqttConnection();
void callback(char* topic, byte* payload, unsigned int length);

static void aplicaSaidas(bool ligar);
void setEsteira(bool ligar, bool publicarEstado);

void setup() {
  Serial.begin(115200);

  pinMode(PIN_LIGAR, OUTPUT);
  pinMode(PIN_DESLIGAR, OUTPUT);

  digitalWrite(PIN_LIGAR, PIN_INACTIVE);
  digitalWrite(PIN_DESLIGAR, PIN_INACTIVE);
  esteiraLigada = false;

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  configWifi();
  lastCmdMs = millis();
}

void loop() {
  taConectado();

  if (esteiraLigada && (millis() - lastCmdMs) > CMD_TIMEOUT_MS) {
    Serial.println("Fail-safe: timeout sem comando -> DESLIGANDO");
    setEsteira(false, true);
  }
}

static void aplicaSaidas(bool ligar) {
  if (ligar) {
    digitalWrite(PIN_LIGAR, PIN_ACTIVE);
    digitalWrite(PIN_DESLIGAR, PIN_INACTIVE);
  } else {
    digitalWrite(PIN_DESLIGAR, PIN_ACTIVE);
    digitalWrite(PIN_LIGAR, PIN_INACTIVE);
  }
}

void setEsteira(bool ligar, bool publicarEstado) {
  if (esteiraLigada == ligar) {
    lastCmdMs = millis();
    return;
  }

  aplicaSaidas(ligar);
  esteiraLigada = ligar;
  lastCmdMs = millis();

  const char* state = esteiraLigada ? "LIGADA" : "DESLIGADA";
  Serial.print("Esteira -> ");
  Serial.println(state);

  if (publicarEstado && client.connected()) {
    client.publish(topico_esteira_state, state, true);
  }
}