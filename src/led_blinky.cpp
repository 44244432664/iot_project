#include "led_blinky.h"

int interval[] = {500, 1000, 2000};

void led_blinky(void *pvParameters){
  pinMode(LED_GPIO, OUTPUT);
  // while(1) {                        
  //   digitalWrite(LED_GPIO, HIGH);  // turn the LED ON
  //   vTaskDelay(1000);
  //   digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
  //   vTaskDelay(1000);
  // }

  // sensorData copy;
  // lightCommand cmd;
  lightState state;
  lightMode mode;
  // int mode;

  while (1) {
    if (xQueueReceive(lightStateCmd, &state, portMAX_DELAY) == pdPASS) {
        // Process LED command
        xQueueSend(lightStateCmd, &state, 0);  // Re-send data back to queue for other tasks
    }

    if (xQueueReceive(lightModeCmd, &mode, portMAX_DELAY) == pdPASS) {
        // copy = glob_sensorData;
        xQueueSend(lightModeCmd, &mode, 0);  // Re-send data back to queue for other tasks
    }

    // if (blink_state){
    if (state.blinkState){
      // if (xQueueReceive(pressQueue, &copy, portMAX_DELAY) == pdPASS) {
      //   // copy = glob_sensorData;
      //   xQueueSend(pressQueue, &copy, 0);  // Re-send data back to queue for other tasks
      // }
      // else {
      //   vTaskDelay(500);
      //   continue;
      // }
      // glob_blink_mode = int(ceil(glob_temperature)) % 3;
      // int blinkMode = int(ceil(copy.temperature)) % 3;
      // cmd.blinkMode = blinkMode;
      int blinkMode = mode.blinkMode;
      // int blinkMode = mode;
      if (blinkMode ==2){
        digitalWrite(LED_GPIO, HIGH);  // turn the LED ON  
      }
      else{
        digitalWrite(LED_GPIO, HIGH);  // turn the LED ON
        vTaskDelay(interval[blinkMode]);  // wait for predetermined interval
        digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
        vTaskDelay(interval[blinkMode]);
      }
    }
    else {
      digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
      vTaskDelay(500);
    }
    // xQueueSend(lightStateCmd, &state, 0);  // Re-send data back to queue for other tasks
  }
}