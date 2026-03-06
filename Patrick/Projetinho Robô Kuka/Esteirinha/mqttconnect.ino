#include <PubSubClient.h>
#include "env.h"

extern PubSubClient client;
extern uint32_t lastMqttAttemptMs;

extern void setEsteira(bool ligar, bool publicarEstado);

void callback(char* topic, byte* payload, unsigned int length) {
  String t(topic);

  String msg;
  msg.reserve(length);
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();
  msg.toUpperCase();

  if (t == String(topico_esteira_cmd)) {
    if (msg == "LIGADA" || msg == "ON" || msg == "1") {
      setEsteira(true, true);
    } else if (msg == "DESLIGADA" || msg == "OFF" || msg == "0") {
      setEsteira(false, true);
    } else {
      Serial.print("Comando ignorado: '");
      Serial.print(msg);
      Serial.println("'");
    }
  }
}

bool attemptMqttConnection() {
  String clientId = String(mqtt_client_id) + "_" + String(WiFi.macAddress());
  Serial.print("Tentando MQTT como: ");
  Serial.print(clientId);
  Serial.print(" ... ");

  const bool ok = client.connect(
    clientId.c_str(),
    NULL, NULL,
    topico_status, 0, true, "OFFLINE"
  );

  if (ok) {
    Serial.println("CONECTADO!");
    client.publish(topico_status, "ONLINE", true);

    client.subscribe(topico_esteira_cmd);
    client.publish(topico_esteira_state, "DESLIGADA", true);

    return true;
  }

  Serial.print("Falha. rc=");
  Serial.println(client.state());
  return false;
}

void taConectado() {
  if (WiFi.status() != WL_CONNECTED) return;

  if (!client.connected()) {
    const uint32_t now = millis();
    if (now - lastMqttAttemptMs >= 3000) {
      lastMqttAttemptMs = now;
      attemptMqttConnection();
    }
  } else {
    client.loop();
  }
}