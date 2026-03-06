#ifndef ENV_H
#define ENV_H

#define WIFI_SSID "BTIA_SON5CT"
#define WIFI_PASS "IUVr4qSh8kQe"

#define BLUE 5
#define WHITE 4 
#define GREEN 2                                                            

const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_client_id = "ESP32_leleca"; 

const char* topico_status = "dta/status";

const char* topico_clp = "dta/status/leds";

const char* topico_esteira = "dta/esteira";
const char* topico_LDR = "dta/LDR";

const int   mqtt_port = 1883;

#endif