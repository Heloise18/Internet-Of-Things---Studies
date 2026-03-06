#ifndef ENV_H
#define ENV_H

#define WIFI_SSID "iPhone de Patrick"
#define WIFI_PASS "quadrado1"

const char* mqtt_server    = "broker.hivemq.com";
const int   mqtt_port      = 1883;
const char* mqtt_client_id = "esp32_esteira_actuator";

const char* topico_esteira_cmd   = "dta/esteira/cmd";
const char* topico_esteira_state = "dta/esteira/state";
const char* topico_status        = "dta/device/esteira_actuator/status";

#endif