#include "coreiot.h"

// ----------- CONFIGURE THESE! -----------
// const char* coreIOT_Server = "app.coreiot.io";  
// // const char* coreIOT_Token = "g7drm1amhd3dchr379xu";   // Device Access Token
// const char* coreIOT_Token = "demotoken1";   // Device Access Token
// const int   mqttPort = 1883;

String WIFI_SSID;
String WIFI_PASS;
String CORE_IOT_TOKEN;
String CORE_IOT_SERVER;
int CORE_IOT_PORT;

// String wifi_ssid = "Redmi K40 Gaming";
// String wifi_password = "dang32664";

// //access json file for secrets
// #include <ArduinoJson.h>
// #include <FS.h>
// // #include <LittleFS.h>
// #include <SPIFFS.h>
// // WiFi credentials
// String wifi_ssid;
// String wifi_password;
// void loadSecrets() {
//   Serial.println("Loading secrets...");

//     if (!SPIFFS.begin(true)) { // Or LittleFS.begin(true)
//       Serial.println("An Error has occurred while mounting SPIFFS");
//       return;
//     }

//   // File file = LittleFS.open("/secrets.json", "r");
//   File file = SPIFFS.open("/secrets.json", "r");
//   if (!file) {
//     Serial.println("Failed to open secrets file");
//     return;
//   }
//   else {
//     Serial.println("Secrets file opened");
//   }

//   DynamicJsonDocument doc(256);
//   file.setTimeout(10000);
//   DeserializationError error = deserializeJson(doc, file);
//   if (error) {
//     Serial.println("Failed to parse secrets file");
//     Serial.println(error.c_str());
//     file.close();
//     return;
//   }
//   else {
//     Serial.println("Secrets file parsed");
//   }

//   WIFI_SSID = doc["wifi_ssid"].as<String>();
//   wifi_ssid = doc["wifi_ssid"].as<String>();
//   WIFI_PASS = doc["wifi_password"].as<String>();
//   wifi_password = doc["wifi_password"].as<String>();
//   CORE_IOT_TOKEN = doc["core_iot_token"].as<String>();
//   CORE_IOT_SERVER = doc["core_iot_server"].as<String>();
//   CORE_IOT_PORT = doc["core_iot_port"].as<String>();

//   Serial.println("Secrets loaded from file:");
//   Serial.println("WiFi SSID: " + doc["wifi_ssid"].as<String>());

//   file.close();

//   Serial.println("Secrets loaded:");
//   Serial.println("WiFi SSID: " + WIFI_SSID);
//   Serial.println("WiFi ssid: " + wifi_ssid);
// }
// ----------------------------------------


// ============ Secrets =============
void loadSecrets()
{
  if (!LittleFS.begin(true))
  {
    Serial.println("An error has occurred while mounting LittleFS");
    return;
  }
  File f = LittleFS.open("/userSecrets.json", "r");
  if (!f)
  {
    Serial.println("Failed to open secrets file for reading");
    return;
  }
  size_t size = f.size();
  if (size > 1024)
  {
    Serial.println("Secrets file size is too large");
    return;
  }
  std::unique_ptr<char[]> buf(new char[size]);
  f.readBytes(buf.get(), size);
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, buf.get());
  if (error)
  {
    Serial.println(error.c_str());
    Serial.println("Failed to parse secrets file");
    return;
  }
  WIFI_SSID = doc["ssid"].as<String>();
  WIFI_PASS = doc["password"].as<String>();
  CORE_IOT_TOKEN = doc["token"].as<String>();
  CORE_IOT_SERVER = doc["server"].as<String>();
  CORE_IOT_PORT = doc["port"].as<int>();
  Serial.println("Secrets loaded in coreiot");
}

bool check()
{
  if (!LittleFS.begin(true))
  {
    Serial.println("An error has occurred while mounting LittleFS");
    return false;
  }
  if (!LittleFS.exists("/userSecrets.json"))
  {
    Serial.println("Secrets file does not exist");
    return false;
  }
  return true;
}

// ============ Core IoT =============

WiFiClient espClient;
PubSubClient client(espClient);
// PubSubClient responseClient(espClient);


void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    if (!check()){
      Serial.println("Secrets file missing or corrupted!");
      return;
    }
    loadSecrets();
    Serial.print("Attempting MQTT connection with: \n");
    Serial.print("ClientID: ESP32Client\n");
    Serial.print("WiFi SSID: ");
    Serial.println(WIFI_SSID);
    Serial.print("WiFi PASS: ");
    Serial.println(WIFI_PASS);
    Serial.print("Server: ");
    Serial.print(CORE_IOT_SERVER);
    Serial.print("\nToken: ");
    Serial.print(CORE_IOT_TOKEN);
    Serial.print("\nPort: ");
    Serial.println(CORE_IOT_PORT);
    // Attempt to connect (username=token, password=empty)
    delay(100);
    // if (client.connect("ESP32Client", coreIOT_Token, NULL)) {
    if (client.connect("ESP32Client", CORE_IOT_TOKEN.c_str(), NULL)) {
    // if (client.connect(coreIOT_Token, coreIOT_Token, NULL)) {
      Serial.println("connected to CoreIOT Server!");
      client.subscribe("v1/devices/me/rpc/request/+");
      Serial.println("Subscribed to v1/devices/me/rpc/request/+");
      // responseClient.subscribe("v1/devices/me/rpc/response/+");
      // Serial.println("Subscribed to v1/devices/me/rpc/response/+");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
  // while(!responseClient.connected()) {
  //   Serial.print("Attempting RESPONSE MQTT connection...");
  //   // Attempt to connect (username=token, password=empty)
  //   if (responseClient.connect("ESP32ResponseClient", coreIOT_Token, NULL)) {
  //     Serial.println("RESPONSE Client connected to CoreIOT Server!");
  //     responseClient.subscribe("v1/devices/me/rpc/response/+");
  //     Serial.println("RESPONSE Client Subscribed to v1/devices/me/rpc/response/+");
  //   } else {
  //     Serial.print("RESPONSE Client failed, rc=");
  //     Serial.print(responseClient.state());
  //     Serial.println(" try again in 5 seconds");
  //     delay(5000);
  //   }
  // }
}


void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.println("] ");

  // Allocate a temporary buffer for the message
  char message[length + 1];
  memcpy(message, payload, length);
  message[length] = '\0';
  Serial.print("Payload: ");
  Serial.println(message);

  // Parse JSON
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, message);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }


  const char* method = doc["method"];
  lightState state;
  if (xQueueReceive(lightStateCmd, &state, 0)) {
    // Serial.println("Failed to receive light state from queue");
    // // Set default states if queue read fails
    // state.blinkState = true;
    // state.neoState = true;
  }
  // if (strcmp(method, "setStateLED") == 0) {
  if (strcmp(method, "set_Blink_state") == false) {
    // Check params type (could be boolean, int, or string according to your RPC)
    // Example: {"method": "setValueLED", "params": "ON"}
    boolean params = doc["params"];
    Serial.print("Params: ");
    Serial.println(params);
    // if (strcmp(params, "ON") == 0) {
    if (params) {
      Serial.println("Device turned ON.");
      //TODO
      // blink_state = true;
      state.blinkState = true;

    } else {   
      Serial.println("Device turned OFF.");
      //TODO
      // blink_state = false;
      state.blinkState = false;
    }
  } 
  if (strcmp(method, "set_NEO_state") == false) {
    boolean params = doc["params"];
    Serial.print("Params: ");
    Serial.println(params);
    // if (strcmp(params, "ON") == 0) {
    if (params) {
      Serial.println("NEO Device turned ON.");
      //TODO
      // neo_state = true;
      state.neoState = true;

    } else {   
      Serial.println("NEO Device turned OFF.");
      //TODO
      // neo_state = false;
      state.neoState = false;
    }
  }

  if (!(strcmp(method, "set_Blink_state") == false) && !(strcmp(method, "set_NEO_state") == false))
  {
    Serial.print("Unknown method: ");
    Serial.println(method);
  }
  xQueueSend(lightStateCmd, &state, 0);
  // String states = "{\"blink_state\":" + String(state.blinkState) + ",\"neo_state\":" + String(state.neoState) + "}";
  // String topic = "v1/devices/me/attributes";
  // client.publish(topic.c_str(), states.c_str());
  // client.publish("v1/devices/me/attributes", states.c_str());
  // Serial.println("Published states: " + states);
  
}


void setup_coreiot(){
  Serial.print("Connecting to WiFi...");
  // WiFi.begin(wifi_ssid, wifi_password);
  WiFi.begin(WIFI_SSID.c_str(), WIFI_PASS.c_str());
  // while (WiFi.status() != WL_CONNECTED) {
  // while (isWifiConnected == false) {

    // delay(500);
    // Serial.print(".");
    // Serial.print("Still trying...");
  // }

  while(1){
    if (xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY)) {
      Serial.println("taken internet");
      // xSemaphoreGive(xBinarySemaphoreInternet);
      break;
    }
    delay(500);
    Serial.print(".");
  }


  Serial.println(" Connected!");

  // client.setServer(coreIOT_Server, mqttPort);
  client.setServer(CORE_IOT_SERVER.c_str(), CORE_IOT_PORT);
  client.setCallback(callback);

}

void coreiot_task(void *pvParameters){

  Serial.println("Core IoT section");

  String telemetry = "v1/devices/me/telemetry";
  String attributes = "v1/devices/me/attributes";

  sensorData copy;
  lightState state;
  // lightMode mode;
  // int mode;
  bool result;

  if (!check()){
    Serial.println("Secrets file missing or corrupted!");
    return;
  }
  loadSecrets();

  setup_coreiot();

  while(1){

      if (!client.connected()) {
          // xSemaphoreGive(xBinarySemaphoreInternet);
          // setup_coreiot();
          reconnect();
      }
      // Serial.println("looping coreiot...");
      client.loop();

      if (xQueueReceive(pressQueue, &copy, portMAX_DELAY) == pdPASS) {
        // copy = glob_sensorData;
        // glob_sensorData = copy;
        // Serial.println("queue to CoreIoT Task received");
        // xQueueSend(pressQueue, &copy, 0);
      }

      if (xQueueReceive(AI_Abnormal_Detect, &result, portMAX_DELAY) == pdPASS) {
          // Process AI result
          // xQueueSend(AI_Abnormal_Detect, &result, 0);  // Re-send data back to queue for other tasks
          // String ai_result = "{\"anomaly_detected\":" + String(result ? "true" : "false") + "}";
          // client.publish(telemetry.c_str(), ai_result.c_str());
          // Serial.println("Published AI result: " + ai_result);
      }

      if (xQueueReceive(lightStateCmd, &state, portMAX_DELAY) == pdPASS) {
          // Process LED command
          xQueueSend(lightStateCmd, &state, 0);  // Re-send data back to queue for other tasks
          String states = "{\"blink_state\":" + String(state.blinkState) + ",\"neo_state\":" + String(state.neoState) + "}";
          client.publish(attributes.c_str(), states.c_str());
          // Serial.println("Published states: " + states);
      }

      String payload = 
        "{\"temp\":" + String(copy.temperature) +
        ",\"humid\":" + String(copy.humidity) +
        ",\"light\":" + String(copy.light) +
        ",\"anomaly_detected\":" + String(result ? "true" : "false") +
        "}";
      client.publish(telemetry.c_str(), payload.c_str());
      Serial.println("Published payload: " + payload);

      vTaskDelay(5000);

      // if (xQueueReceive(lightModeCmd, &mode, portMAX_DELAY) == pdPASS) {
      //     // Process LED command
      //     xQueueSend(lightModeCmd, &mode, 0);  // Re-send data back to queue for other tasks
      // }
      // Serial.println("doing coreiot task...");
      // // Sample payload, publish to 'v1/devices/me/telemetry'
      // String payload = 
      // "{\"temp\":" + String(copy.temperature) +  
      // ",\"humid\":" + String(copy.humidity) + 
      // ",\"light\":" + String(copy.light) + 
      // // ",\"blink_mode\":" + String(glob_blink_mode) +
      // // ",\"blink_mode\":" + String(mode.blinkMode) +
      // ",\"blink_mode\":" + String(mode) +
      // // ",\"humid_level\":" + String(glob_humid_level) +
      // // ",\"humid_level\":" + String(mode.humidLevel) +
      // ",\"humid_level\":" + String(mode) +
      // // ",\"blink_state\":" + String(blink_state) +
      // // ",\"neo_state\":" + String(neo_state) +
      // "}";
      
      // client.publish("v1/devices/me/telemetry", payload.c_str());
      // // String states = "{\"blink_state\":" + String(blink_state) + ",\"neo_state\":" + String(neo_state) + "}";
      // // Serial.println("Published payload: " + payload);
      // String topic = "v1/devices/me/attributes";
      // String states = "{\"blink_state\":" + String(state.blinkState) + ",\"neo_state\":" + String(state.neoState) + "}";
      // // Serial.println("Published states: " + states);

      // xQueueSend(pressQueue, &copy, 0);
      // xQueueSend(lightStateCmd, &state, 0);
      // xQueueSend(lightModeCmd, &mode, 0);
      // vTaskDelay(1000);  // Publish every 10 seconds
      // xSemaphoreGive( xBinarySemaphoreInternet );
  }
}