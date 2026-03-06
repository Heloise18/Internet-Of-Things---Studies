#ifndef ENV_H
#define ENV_H

#define WIFI_SSID "Heloise Galaxy"
#define WIFI_PASS "Borboleta"
#define pinOut 15
#define SERVOMIN 150  // Minimum pulse length for 0 degrees
#define SERVOMAX 300  // Maximum pulse length for 90 degrees
#define I2C_SDA 21
#define I2C_SCL 22                                                       //led que já vem soldado na esp32 

const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_client_id = "ESP32_leleca"; 
const char* topico_esteira = "dta/infra";
const char* topico_rampa = "dta/rampa";
const int   mqtt_port = 1883;


#endif