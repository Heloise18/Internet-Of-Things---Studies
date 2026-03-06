#include <WiFi.h>
#include <PubSubClient.h>
#include "env.h"
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

String esteiraStatus = "";

WiFiClient espClient;
PubSubClient client(espClient);

hw_timer_t* timer = NULL;
unsigned long tempo = 0;
bool isConnected = false;

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

//callback do wifi
void WiFiEvent(WiFiEvent_t event) {
  switch (event) {
    case ARDUINO_EVENT_WIFI_STA_GOT_IP:
      Serial.println("WiFi Conectado! IP: " + WiFi.localIP().toString());
      break;
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:
      Serial.println("WiFi perdido. O driver tentará reconectar sozinho...");
      break;
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  String guardar = String(topic);

  String msg = "";
  for (unsigned int i = 0; i < length; i++) {  //transforma o payload recebido do mqtt para string
    msg += (char)payload[i];
  }

  if (String(topic) == "dta/esteira") {
    esteiraStatus = msg;
  }

  //&& esteiraStatus == "fim


  // client.publish(topico_led, color.c_str(), true);
  Serial.print("Mensagem no tópico: ");
  Serial.println(String(topic));

  Serial.println(msg);
}

boolean attemptMqttConnection() {  //função de Tentativa de Conexão (Retorna true/false, não trava o código)

  String clientId = String(mqtt_client_id) + "_" + String(WiFi.macAddress());  //gera ID Único (Evita colisão entre alunos)

  Serial.print("Tentando MQTT como: " + clientId + "... ");

  if (client.connect(
        clientId.c_str(),  //ID DO CLIENTE: Quem sou eu? (Ex: "ESP32_Patrick_MAC")
        NULL,              //USUÁRIO: Tem login? (NULL pois o HiveMQ é público/anônimo)
        NULL,              //SENHA: Tem senha? (NULL pois o HiveMQ é público/anônimo)
        topico_rampa,      //TÓPICO DO TESTAMENTO (LWT): Onde publicar se a conexão cair?
        0,                 //QoS DO TESTAMENTO: Qual a prioridade? (0 = mais rápido/leve)
        true,              //RETAIN (FIXAR): true = A mensagem fica "colada" no tópico
        "OFFLINE"          //MENSAGEM DO TESTAMENTO: O que o Broker deve gritar por mim?
        )) {

    Serial.println("CONECTADO!");  //assina o tópico de comando
    return true;
  } else {
    Serial.print("Falha. rc=");
    Serial.print(client.state());
    return false;
  }
}

void IRAM_ATTR onTimer() {
  if (!isConnected)  //interrupção a cada 1ms, só incrementa se não estiver conectado
    tempo++;
}

void setup() {

  Serial.begin(115200);
  //configuração do wifi
  WiFi.onEvent(WiFiEvent);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  //configuração do mqtt
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  //configuração do timer
  timer = timerBegin(1000000);
  timerAttachInterrupt(timer, &onTimer);
  timerAlarm(timer, 1000, true, 0);

  Serial.begin(115200);
  delay(2000);  // Allow time for Serial Monitor to connect
  Serial.println("Starting...");

  // Initialize I2C with custom SDA and SCL pins
  if (Wire.begin(I2C_SDA, I2C_SCL)) {
    Serial.println("I2C initialized successfully.");
  } else {
    Serial.println("I2C initialization failed!");
    while (true)
      ;  // Stop execution if I2C fails
  }

  // Initialize PCA9685
  pwm.begin();
  pwm.setPWMFreq(60);
  Serial.println("PCA9685 initialized.");
  cancela(14, 0);
}

bool ativado = false;

void loop() {
  taConectado();
  if(!ativado && digitalRead(pinOut) == HIGH)
  {
    Serial.println(digitalRead(pinOut));
    delay(100);

    cancela(14, 1);
    delay(200);
    cancela(15, 0);
    delay(200);
    cancela(15, 1);
    delay(200);
    cancela(14, 0);
    
    ativado = true;
  }

  if (digitalRead(pinOut) == LOW) {
    client.publish(topico_rampa, "fim");
    ativado = false;
  }

  delay(2000);
}

void taConectado() {
  if (!client.connected()) {
    isConnected = false;
    if (tempo > 5000) {  // Só tenta conectar se já passaram 5 segundos desde a última vez
      tempo = 0;
      if (attemptMqttConnection())  // Tenta conectar. Se falhar, o loop continua rodando (não trava o Wi-Fi)
        tempo = 0;
    }
  } else {
    isConnected = true;
    client.loop();  // Se está conectado, mantém o Keep Alive
  }
}

void cancela(int servo, int estado) {
  if (estado == 1){ //1 = abre - 0 = fecha
    for (int pulse = 300; pulse <= 600; pulse++) {
      pwm.setPWM(servo, 0, pulse);  // Move servo on channel
    }
  } else {
    for (int pulse = 600; pulse >= 300; pulse--) {
      pwm.setPWM(servo, 0, pulse);  // Move servo on channel
    }
  }
}


