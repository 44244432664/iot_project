#include "global.h"

#include "led_blinky.h"
#include "neo_blinky.h"
#include "temp_humi_monitor.h"
#include "mainserver.h"
#include "tinyml.h"
#include "coreiot.h"

// include task
#include "task_check_info.h"
#include "task_toogle_boot.h"
#include "task_wifi.h"
#include "task_webserver.h"
#include "task_core_iot.h"



// void task_1(void *pvParameters)
// {
//    static uint32_t YOUR_VALUE= 0;
//     while (1) {
//                 YOUR_VALUE++
//                 xQueueSend(pressQueue, &YOUR_VALUE, 0);
//                 vTaskDelay(pdMS_TO_TICKS(10));
//     }
// }
// void task_blink_led(void *pvParameters)
// {
//     uint32_t receivedVALUE = 0;
  
//     while (1) {
        
//         if (xQueueReceive(pressQueue, &receivedVALUE , portMAX_DELAY)) {
//             Serial.printf("Value: ", receivedVALUE );
//         }
//     }
// }
// void setup(void)
// {
   
//   // Create queue to hold uint32_t values
//     pressQueue = xQueueCreate(QUEUE_LENGTH, sizeof(uint32_t));

//     // Create tasks
//     xTaskCreate(task_1, "Task 1", 2048, NULL, 10, NULL);
//     xTaskCreate(task_2,  "Task 2", 2048, NULL,  5, NULL);
// }

// void loop(){}




void main_server(void *pvParameters)
{
  check_info_File(0);
  while(1) {
    if (check_info_File(1))
    {
      if (!Wifi_reconnect())
      {
        Webserver_stop();
      }
      else
      {
        CORE_IOT_reconnect();
      }
    }
    Webserver_reconnect();
  }
}

void setup()
{
  Serial.begin(115200);
  // check_info_File(0);

  Serial.println("System starting...");

  // pressQueue = xQueueCreate(QUEUE_LENGTH, sizeof(sensorData));
  lightState state;
  state.blinkState = true;
  state.neoState = true;
  xQueueSend(lightStateCmd, &state, 0);

  xTaskCreate(temp_humi_monitor, "Task TEMP HUMI Monitor", 2048, NULL, 2, NULL);
  
  xTaskCreate(led_blinky, "Task LED Blink", 2048, NULL, 2, NULL);
  xTaskCreate(neo_blinky, "Task NEO Blink", 2048, NULL, 2, NULL);

  xTaskCreate(lcd_display, "Task LCD Display", 2048, NULL, 2, NULL);

  xTaskCreate(main_server_task, "Task Main Server" ,8192  ,NULL  ,2 , NULL);
  // xTaskCreate(main_server_task, "Task Main Server" ,6144  ,NULL  ,2 , NULL);
  // xTaskCreate(main_server_task, "Task Main Server" ,10240  ,NULL  ,2 , NULL);

  // // xSemaphoreGive( xBinarySemaphoreInternet );
  xTaskCreate(coreiot_task, "CoreIOT Task" ,4096  ,NULL  ,2 , NULL);
  // xTaskCreate(coreiot_task, "CoreIOT Task" ,2048  ,NULL  ,2 , NULL);

  xTaskCreate( tiny_ml_task, "Tiny ML Task" ,2048  ,NULL  ,2 , NULL);

  // xTaskCreate(main_server, "Main Server", 8192, NULL, 1, NULL);
  
  
  // xTaskCreate(Task_Toogle_BOOT, "Task_Toogle_BOOT", 4096, NULL, 2, NULL);
}

void loop()
{
  // if (check_info_File(1))
  // {
  //   if (!Wifi_reconnect())
  //   {
  //     Webserver_stop();
  //   }
  //   else
  //   {
  //     CORE_IOT_reconnect();
  //   }
  // }
  // Webserver_reconnect();
  // Serial.println("Looping...");
  // delay(1000);
}