// #include "task_check_info.h"

// String WIFI_SSID;
// String WIFI_PASS;
// String CORE_IOT_TOKEN;
// String CORE_IOT_SERVER;
// int CORE_IOT_PORT;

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
// //   CORE_IOT_TOKEN = doc["token"].as<String>();
// //   CORE_IOT_SERVER = doc["server"].as<String>();
// //   CORE_IOT_PORT = doc["port"].as<int>();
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


// void Load_info_File()
// {
//   Serial.println("Loading Info from File...");
//   // File file = LittleFS.open("/info.dat", "r");
//   File file = LittleFS.open("/secrets.json", "r");
//   if (!file)
//   {
//     Serial.println("file not exist");
//     return;
//   }
//   DynamicJsonDocument doc(4096);
//   DeserializationError error = deserializeJson(doc, file);
//   if (error)
//   {
//     Serial.print(F("deserializeJson() failed: "));
//   }
//   else
//   {
//     // WIFI_SSID = strdup(doc["WIFI_SSID"]);
//     // WIFI_PASS = strdup(doc["WIFI_PASS"]);
//     // CORE_IOT_TOKEN = strdup(doc["CORE_IOT_TOKEN"]);
//     // CORE_IOT_SERVER = strdup(doc["CORE_IOT_SERVER"]);
//     // CORE_IOT_PORT = strdup(doc["CORE_IOT_PORT"]);
//     WIFI_SSID = strdup(doc["wifi_ssid"]);
//     WIFI_PASS = strdup(doc["wifi_pass"]);
//     CORE_IOT_TOKEN = strdup(doc["core_iot_token"]);
//     CORE_IOT_SERVER = strdup(doc["core_iot_server"]);
//     CORE_IOT_PORT = (doc["core_iot_port"]);
//   }
//   file.close();
//   Serial.println("Loaded Info from File:");
//   Serial.println(WIFI_SSID);
//   Serial.println(WIFI_PASS);
// }

// void Delete_info_File()
// {
//   // if (LittleFS.exists("/info.dat"))
//   // {
//   //   LittleFS.remove("/info.dat");
//   // }

//   if (LittleFS.exists("/secrets.json"))
//   {
//     LittleFS.remove("/secrets.json");
//   }
//   ESP.restart();
// }

// void Save_info_File(String wifi_ssid, String wifi_pass, String CORE_IOT_TOKEN, String CORE_IOT_SERVER, String CORE_IOT_PORT)
// {
//   Serial.println(wifi_ssid);
//   Serial.println(wifi_pass);

//   DynamicJsonDocument doc(4096);
//   // doc["WIFI_SSID"] = wifi_ssid;
//   // doc["WIFI_PASS"] = wifi_pass;
//   // doc["CORE_IOT_TOKEN"] = CORE_IOT_TOKEN;
//   // doc["CORE_IOT_SERVER"] = CORE_IOT_SERVER;
//   // doc["CORE_IOT_PORT"] = CORE_IOT_PORT;

//   doc["wifi_ssid"] = wifi_ssid;
//   doc["wifi_pass"] = wifi_pass;
//   doc["core_iot_token"] = CORE_IOT_TOKEN;
//   doc["core_iot_server"] = CORE_IOT_SERVER;
//   doc["core_iot_port"] = CORE_IOT_PORT;

//   // File configFile = LittleFS.open("/info.dat", "w");
//   File configFile = LittleFS.open("/secrets.json", "w");
//   if (configFile)
//   {
//     serializeJson(doc, configFile);
//     configFile.close();
//   }
//   else
//   {
//     Serial.println('Unable to save the configuration.');
//   }
//   ESP.restart();
// };

// bool check_info_File(bool check)
// {
//   if (!check)
//   {
//     if (!LittleFS.begin(true))
//     {
//       Serial.println("❌ Lỗi khởi động LittleFS!");
//       return false;
//     }
//   }
//   Load_info_File();
//   if (WIFI_SSID.isEmpty() && WIFI_PASS.isEmpty())
//   {
//     if (!check)
//     {
//       startAP();
//     }
//     return false;
//   }
//   return true;
// }