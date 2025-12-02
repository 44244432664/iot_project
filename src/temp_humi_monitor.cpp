#include "temp_humi_monitor.h"
DHT20 dht20;
LiquidCrystal_I2C lcd(33,16,2);
// BH1750 lightMeter;
const int ldrPin = 2; // Or your chosen GPIO pin



void temp_humi_monitor(void *pvParameters){

    Wire.begin(11, 12);
    // Wire.begin();
    Serial.begin(115200);
    dht20.begin();
    // lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE);

    // uint32_t temperature = 35;
    // uint32_t humidity = 54;
    // float light = 300;

    sensorData sensor;
    // lightMode mode;
    // int mode;
    lightMode mode;

    while (1){
    //     /* code */

        const TickType_t xDelay = pdMS_TO_TICKS(10);

        // if (xQueueReceive(pressQueue, &sensor, portMAX_DELAY) == pdPASS) {
        //   // Successfully received data from the queue
        //   Serial.println("queue to temp_humi_monitor Task received");
        // }
        
        dht20.read();
        // Reading temperature in Celsius
        // uint32_t temperature = dht20.getTemperature();
        sensor.temperature = dht20.getTemperature();
        // Reading humidity
        // uint32_t humidity = dht20.getHumidity();
        sensor.humidity = dht20.getHumidity();
        // Simulate light sensor reading
        // sensor.light = lightMeter.readLightLevel();
        sensor.light = analogRead(ldrPin);

        if (sensor.temperature < 22){
            mode.blinkMode = 0; // Cold
        } else if (sensor.temperature >=22 && sensor.temperature <=32){
            mode.blinkMode = 1; // Normal
        } else {
            mode.blinkMode = 2; // Hot
        }

        if (sensor.humidity < 60){
            mode.humidLevel = 0; // Low
        } else if (sensor.humidity >=60 && sensor.humidity <=80){
            mode.humidLevel = 1; // Medium
        } else {
            mode.humidLevel = 2; // High
        }

        
        xQueueSend(pressQueue, &sensor, 10);
        xQueueSend(lightModeCmd, &mode, 10);
        
        
        // mode.blinkMode = int(ceil(sensor.temperature)) % 3;
        // mode.humidLevel = int(floor(sensor.humidity)) % 3;
        // xQueueSend(lightModeCmd, &mode, 100);

        vTaskDelay(1000);
        // // Check if any reads failed and exit early
        // if (isnan(temperature) || isnan(humidity)) {
        //     Serial.println("Failed to read from DHT sensor!");
        //     temperature = humidity =  -1;
        //     //return;
        // }

        // //Update global variables for temperature and humidity
        // glob_temperature = temperature;
        // glob_humidity = humidity;
        // glob_light = light;

        

              
        // Serial.print("Humidity: ");
        // Serial.print(humidity);
        // Serial.print("%  Temperature: ");
        // Serial.print(temperature);
        // Serial.println("°C");
        // Serial.print("Light: ");
        // Serial.print(light);
        // Serial.println(" lux");

        // temperature += 0.1;
        // humidity += 0.1;

        
        
        // vTaskDelay(xDelay);
    }
    
}

void lcd_display(void *pvParameters) {

    lcd.begin();
    lcd.backlight();

    sensorData copy;
    lightMode mode;
    // int mode;
    bool result;

    while (1) {

        if (xQueueReceive(pressQueue, &copy, portMAX_DELAY) == pdPASS) {
          // Successfully received data from the queue
          // glob_sensorData = copy;
          xQueueSend(pressQueue, &copy, 0);
        //   Serial.println("queue to LCD Task received");
        }
        if (xQueueReceive(lightModeCmd, &mode, portMAX_DELAY) == pdPASS) {
          // Successfully received data from the queue
          // glob_sensorData = copy;
          xQueueSend(lightModeCmd, &mode, 0);
        }
        if (xQueueReceive(AI_Abnormal_Detect, &result, portMAX_DELAY) == pdPASS) {
          // Successfully received data from the queue
          xQueueSend(AI_Abnormal_Detect, &result, 0);
        }
        
        // Print the results with accuracy 1 decimal place
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("T:");
        lcd.print(copy.temperature, 1);
        lcd.print("*C");
        lcd.print(" H:");
        lcd.print(copy.humidity, 1);
        lcd.print("%");
        lcd.setCursor(0,1);
        lcd.print("L:");
        lcd.print(copy.light);
        lcd.print(" lx");

        vTaskDelay(3000);

        lcd.clear();
        lcd.setCursor(0,0);

        // if (mode.blinkMode == 0){
        if (mode.blinkMode == 0){
            lcd.print("T:Cold");
        // } else if (mode.blinkMode == 1){
        } else if (mode.blinkMode == 1){
            lcd.print("T:Normal");
        } else {
            lcd.print("T:Hot");
        }
        // lcd.setCursor(0,1);
        lcd.print(" ");
        // if (mode.humidLevel == 0){
        if (mode.humidLevel == 0){
            lcd.print("H:Low");
        // } else if (mode.humidLevel == 1){
        } else if (mode.humidLevel == 1){
            lcd.print("H:Medium");
        } else {
            lcd.print("H:High");
        }
        lcd.setCursor(0,1);
        lcd.print("Anomaly: ");
        if (result){
            lcd.print("Yes");
        } else {
            lcd.print("No");
        }
        vTaskDelay(3000);
    }
}