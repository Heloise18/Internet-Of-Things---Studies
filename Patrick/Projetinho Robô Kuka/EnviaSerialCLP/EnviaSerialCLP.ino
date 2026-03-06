#include <WiFi.h>
#include <PubSubClient.h>

#define WIFI_SSID "iPhone de Patrick"
#define WIFI_PASS "quadrado1"

const char* mqtt_server    = "broker.hivemq.com";
const int   mqtt_port      = 1883;
const char* mqtt_client_id = "esp32_bridge_serial";

const char* topico_esteira_cmd     = "dta/esteira/cmd";
const char* topico_esteira_state   = "dta/esteira/state";
const char* topico_sensor_event    = "dta/esteira/sensor/event";
const char* topico_status          = "dta/device/bridge/status";

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMqttAttemptMs = 0;
unsigned long lastWifiLogMs = 0;
const unsigned long MQTT_RETRY_MS = 3000;

static String readLineSerial();
static void publishCmdToMQTT(const String& cmd);
static void printToPython(const String& line);

void callback(char* topic, byte* payload, unsigned int length) {
  String t(topic);

  String msg;
  msg.reserve(length);
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();

  if (t == String(topico_sensor_event)) {
    msg.toUpperCase();
    if (msg == "OBJETO_INICIO" || msg == "OBJETO_FIM") {
      printToPython("obj_esteira:" + msg);
    } else {
      printToPython("mqtt:" + t + ":" + msg);
    }
    return;
  }

  if (t == String(topico_esteira_state)) {
    String up = msg; up.toUpperCase();
    printToPython("esteira_state:" + up);
    return;
  }

  printToPython("mqtt:" + t + ":" + msg);
}

void WiFiEvent(WiFiEvent_t event) {
  switch (event) {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      Serial.println("WiFi Conectado! IP: " + WiFi.localIP().toString());
      break;
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      Serial.println("WiFi perdido. Reconectando...");
      break;
    default:
      break;
  }
}

void configWifi() {
  WiFi.onEvent(WiFiEvent);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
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
    client.subscribe(topico_sensor_event);
    client.subscribe(topico_esteira_state);
    return true;
  }

  Serial.print("Falha. rc=");
  Serial.println(client.state());
  return false;
}

void taConectado() {
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWifiLogMs > 5000) {
      lastWifiLogMs = millis();
      Serial.println("Aguardando WiFi...");
    }
    return;
  }

  if (!client.connected()) {
    unsigned long now = millis();
    if (now - lastMqttAttemptMs >= MQTT_RETRY_MS) {
      lastMqttAttemptMs = now;
      attemptMqttConnection();
    }
  } else {
    client.loop();
  }
}

void setup() {
  Serial.begin(115200);
  configWifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  delay(200);
  printToPython("bridge:ONLINE");
}

void loop() {
  taConectado();

  if (Serial.available() > 0) {
    String msg = readLineSerial();
    msg.trim();
    if (msg.length() == 0) return;

    msg.toUpperCase();

    if (msg == "LIGADA" || msg == "DESLIGADA") {
      publishCmdToMQTT(msg);
    } else if (msg == "PING") {
      printToPython("bridge:PONG");
    } else {
      printToPython("bridge:cmd_invalido:" + msg);
    }
  }
}

static String readLineSerial() {
  String line = Serial.readStringUntil('\n');
  line.replace("\r", "");
  return line;
}

static void publishCmdToMQTT(const String& cmd) {
  if (!client.connected()) {
    printToPython("bridge:mqtt_offline");
    return;
  }
  client.publish(topico_esteira_cmd, cmd.c_str(), false);
  printToPython("bridge:cmd_pub:" + cmd);
}

static void printToPython(const String& line) {
  Serial.println(line);
}