#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"

#include <LittleFS.h>

// extern float glob_temperature;
// extern float glob_humidity;
// extern float glob_light;
// extern int glob_blink_mode;
// extern int glob_humid_level;


#define QUEUE_LENGTH       1

struct sensorData {
    float temperature;
    float humidity;
    int light;
};

struct lightMode {
    int blinkMode;
    int humidLevel;;
};

struct lightState {
    bool blinkState = true;
    bool neoState = true;
};

// struct wifi {
//     String ssid;
//     String password;
//     String token;
//     String server;
//     int port;
// };


// extern sensorData glob_sensorData;
// extern QueueHandle_t qled;
// extern QueueHandle_t qneo;
// extern QueueHandle_t qweb;

extern QueueHandle_t pressQueue;
extern QueueHandle_t lightStateCmd;
extern QueueHandle_t lightModeCmd;
extern QueueHandle_t AI_Abnormal_Detect;
// extern QueueHandle_t wifiQueue;

// extern String WIFI_SSID;
// extern String WIFI_PASS;
// extern String CORE_IOT_TOKEN;
// extern String CORE_IOT_SERVER;
// extern String CORE_IOT_PORT;

// extern boolean isWifiConnected;
extern SemaphoreHandle_t xBinarySemaphoreInternet;

// extern String wifi_ssid;
// extern String wifi_password;
// extern String ssid;
// extern String password;

// extern boolean blink_state;
// extern boolean neo_state;
#endif