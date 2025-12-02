#include "global.h"
// float glob_temperature = 0;
// float glob_humidity = 0;
// float glob_light = 0;


QueueHandle_t pressQueue = xQueueCreate(QUEUE_LENGTH, sizeof(sensorData));
QueueHandle_t lightStateCmd = xQueueCreate(QUEUE_LENGTH, sizeof(lightState));
QueueHandle_t lightModeCmd = xQueueCreate(QUEUE_LENGTH, sizeof(lightMode));
// QueueHandle_t lightModeCmd = xQueueCreate(QUEUE_LENGTH, sizeof(int));
QueueHandle_t AI_Abnormal_Detect = xQueueCreate(QUEUE_LENGTH, sizeof(bool));
// void initGlobalQueues() {
//     pressQueue = xQueueCreate(QUEUE_LENGTH, sizeof(sensorData));
//     lightStateCmd = xQueueCreate(QUEUE_LENGTH, sizeof(lightState));
//     lightModeCmd = xQueueCreate(QUEUE_LENGTH, sizeof(lightMode));
// }    

// sensorData glob_sensorData;
// QueueHandle_t qled;
// QueueHandle_t qneo;
// QueueHandle_t qweb;

// int glob_blink_mode = 1;
// int glob_humid_level = 2;
// boolean blink_state = true;
// boolean neo_state = true;

// String WIFI_SSID = "Redmi K40 Gaming";
// String WIFI_PASS = "dang32664";
// String CORE_IOT_TOKEN = "demotoken1";
// String CORE_IOT_SERVER = "app.coreiot.io";
// String CORE_IOT_PORT = "1883";

// String WIFI_SSID;
// String WIFI_PASS;
// String CORE_IOT_TOKEN;
// String CORE_IOT_SERVER;
// String CORE_IOT_PORT;

// String ssid = "ESP32-YOUR NETWORK HERE!!!";
// String ssid = "Luma-ESP32";
// String password = "12345678";
// String wifi_ssid = "abcde";
// String wifi_password = "123456789";
// String wifi_ssid = "Redmi K40 Gaming";
// String wifi_password = "dang32664";
// String wifi_ssid;
// String wifi_password;
// boolean isWifiConnected = false;
SemaphoreHandle_t xBinarySemaphoreInternet = xSemaphoreCreateBinary();


