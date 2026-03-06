#include <WiFi.h>
#include <PubSubClient.h>

#define WIFI_SSID "Miauu"
#define WIFI_PASS "Soulinda"

const char* mqtt_server    = "broker.hivemq.com";
const char* mqtt_client_id = "esp32_jhenie";
const char* topico_suporte = "dta/suporte";
const char* topico_esteira = "dta/esteira";
const char* topico_position = "dta/robo";
const char* topico_temp = "dta/temp";
const char* topico_infra = "dta/infra";
const char* topico_bolinha = "dta/bolinha";
const int   mqtt_port = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

bool isConnected = false;
unsigned long lastAttempt = 0;
const unsigned long intervalo = 5000;


void callback(char* topic, byte* payload, unsigned int length);
void configWifi();
void taConectado();
boolean attemptMqttConnection();

void setup() {
  Serial.begin(115200);

  configWifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

// MQTT

void loop() {
  taConectado();

  if (Serial.available() > 0) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();

    if (msg == "LIGADA" || msg == "DESLIGADA" || msg == "ROBO_MOVE") {
      Serial.print("Mensagem válida recebida do Python: ");
      Serial.println(msg);
      client.publish(topico_esteira, msg.c_str());
    } else {
      Serial.print("Mensagem inválida recebida do Python: ");
      Serial.println(msg);
    }
  }
}

void taConectado() {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  if (!client.connected()) {
    isConnected = false;

    if (millis() - lastAttempt > intervalo) {
      lastAttempt = millis();
      attemptMqttConnection();
    }

  } else {
    isConnected = true;
    client.loop();
  }
}

boolean attemptMqttConnection() {
  String clientId = String(mqtt_client_id) + "_" + String(WiFi.macAddress());

  Serial.print("Tentando MQTT como: ");
  Serial.print(clientId);
  Serial.println(" ... ");

  if (client.connect(clientId.c_str(), NULL, NULL, topico_suporte, 0, true, "OFFLINE")) {
    Serial.println("CONECTADO!");
    client.subscribe(topico_suporte);
    return true;
  } else {
    Serial.print("Falha. rc=");
    Serial.println(client.state());
    return false;
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("MSG recebida no tópico: ");
  Serial.println(topic);
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  Serial.print("Mensagem: ");
  Serial.println(msg);
}

// WIFI

void WiFiEvent(WiFiEvent_t event) {                                              
  switch(event) {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      Serial.print("WiFi Conectado! IP: ");
      Serial.println(WiFi.localIP());
      break;
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      Serial.println("WiFi perdido. Tentando reconectar...");
      break;
    default:
      break;
  }
}

void configWifi() {
  WiFi.onEvent(WiFiEvent);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Conectando ao WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
}