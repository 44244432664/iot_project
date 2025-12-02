// #include "task_wifi.h"

// String WIFI_SSID;
// String WIFI_PASS;

// // void read_secrets()
// // {
// //   if (!LittleFS.begin(true))
// //   {
// //     Serial.println("An error has occurred while mounting LittleFS");
// //     return;
// //   }
// //   File f = LittleFS.open("/secrets.json", "r");
// //   if (!f)
// //   {
// //     Serial.println("Failed to open secrets file for reading");
// //     return;
// //   }
// //   size_t size = f.size();
// //   if (size > 1024)
// //   {
// //     Serial.println("Secrets file size is too large");
// //     return;
// //   }
// //   std::unique_ptr<char[]> buf(new char[size]);
// //   f.readBytes(buf.get(), size);
// //   StaticJsonDocument<256> doc;
// //   DeserializationError error = deserializeJson(doc, buf.get());
// //   if (error)
// //   {
// //     Serial.println(error.c_str());
// //     Serial.println("Failed to parse secrets file");
// //     return;
// //   }
// //   WIFI_SSID = doc["ssid"].as<String>();
// //   WIFI_PASS = doc["password"].as<String>();
// // //   CORE_IOT_TOKEN = doc["token"].as<String>();
// // //   CORE_IOT_SERVER = doc["server"].as<String>();
// // //   CORE_IOT_PORT = doc["port"].as<int>();
// //   Serial.println("Secrets loaded in coreiot");
// // }

// // bool check_secrets()
// // {
// //   if (!LittleFS.begin(true))
// //   {
// //     Serial.println("An error has occurred while mounting LittleFS");
// //     return false;
// //   }
// //   if (!LittleFS.exists("/secrets.json"))
// //   {
// //     Serial.println("Secrets file does not exist");
// //     return false;
// //   }
// //   return true;
// // }


// // void startAP()
// // {
// //     WiFi.mode(WIFI_AP);
// //     WiFi.softAP(String(SSID_AP), String(PASS_AP));
// //     Serial.print("AP IP: ");
// //     Serial.println(WiFi.softAPIP());
// // }

// void startSTA()
// {
//     if (WIFI_SSID.isEmpty())
//     {
//         vTaskDelete(NULL);
//     }

//     WiFi.mode(WIFI_STA);

//     if (WIFI_PASS.isEmpty())
//     {
//         WiFi.begin(WIFI_SSID.c_str());
//     }
//     else
//     {
//         WiFi.begin(WIFI_SSID.c_str(), WIFI_PASS.c_str());
//     }

//     while (WiFi.status() != WL_CONNECTED)
//     {
//         vTaskDelay(100 / portTICK_PERIOD_MS);
//     }
// }

// bool Wifi_reconnect()
// {
//     const wl_status_t status = WiFi.status();
//     if (status == WL_CONNECTED)
//     {
//         return true;
//     }
//     startSTA();
//     return false;
// }
