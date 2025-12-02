#include "neo_blinky.h"


void neo_blinky(void *pvParameters){

    Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    strip.begin();
    // Set all pixels to off to start
    strip.clear();
    strip.show();


    // sensorData copy;
    lightState state;
    lightMode mode;
    // int mode;


    while(1) {
        if (xQueueReceive(lightStateCmd, &state, portMAX_DELAY) == pdPASS) {
            // Process LED command
            xQueueSend(lightStateCmd, &state, 0);  // Re-send data back to queue for other tasks
        }
        if (xQueueReceive(lightModeCmd, &mode, portMAX_DELAY) == pdPASS) {
            // copy = glob_sensorData;
            xQueueSend(lightModeCmd, &mode, 0);  // Re-send data back to queue for other tasks
        }

        // if (neo_state){     
        if (state.neoState){
            // if (xQueueReceive(pressQueue, &copy, portMAX_DELAY) == pdPASS) {
            //     // copy = glob_sensorData;
            //     // glob_sensorData = copy;
            //     xQueueSend(pressQueue, &copy, 0);  // Re
            //     // xQueueSend(pressQueue, &copy, 0);
            // }
            // else {
            //     continue;
            // }
            // glob_humid_level = int(floor(glob_humidity)) % 3;
            // int humidLevel = int(floor(copy.humidity)) % 3;
            // mode.humidLevel = humidLevel;
            if (mode.humidLevel == 0){
            // if (mode == 0){
                // Set pixel to blue if humidity level is 0
                strip.setPixelColor(0, strip.Color(0, 0, 255)); // Set pixel 0 to blue
            } else if (mode.humidLevel == 1){
            // } else if (mode == 1){
                // Set pixel to green if humidity level is 1
                strip.setPixelColor(0, strip.Color(0, 255, 0)); // Set pixel 0 to green
            } else {
                // Set pixel to red if humidity level is other
                strip.setPixelColor(0, strip.Color(255, 0, 0)); // Set pixel 0 to red
            }
            // strip.setPixelColor(0, strip.Color(255, 0, 0)); // Set pixel 0 to red
            strip.show(); // Update the strip

            // Wait for 500 milliseconds
            vTaskDelay(500);

            // Set the pixel to off
            strip.setPixelColor(0, strip.Color(0, 0, 0)); // Turn pixel 0 off
            strip.show(); // Update the strip
            // Wait for another 500 milliseconds
            vTaskDelay(500);
        }
        else {
            // Turn off the NeoPixel
            strip.setPixelColor(0, strip.Color(0, 0, 0)); // Turn pixel 0 off
            strip.show(); // Update the strip
            vTaskDelay(500);
        }

    }
}