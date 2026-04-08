#include <stdio.h> 
#include <string.h> 
#include "freertos/FreeRTOS.h" 
#include "freertos/task.h" 
#include "freertos/queue.h" 
typedef struct { 
char source[15];  
int value;        
} SensorData_t; 
QueueHandle_t xSensorQueue; 
void vTemperatureTask(void *pvParameters); 
void vLightSensorTask(void *pvParameters); 
void vReceiverTask(void *pvParameters); 
void setup() { 
    Serial.begin(115200); 
    Serial.println("--- Starting FreeRTOS Scheduler ---"); 
    xSensorQueue = xQueueCreate(10, sizeof(SensorData_t)); 
    if(xSensorQueue != NULL) { 
        xTaskCreate(vReceiverTask, "Receiver", 2048, NULL, 2, NULL); 
        xTaskCreate(vTemperatureTask, "TempSensor", 2048, NULL, 1, NULL); 
        xTaskCreate(vLightSensorTask, "LightSensor", 2048, NULL, 1, NULL); 
       } else { 
        Serial.println("Failed to create Queue."); 
    } 
} 
void loop() { 
     delay(1000);  
     } 
void vTemperatureTask(void *pvParameters) { 
    SensorData_t data; 
    strcpy(data.source, "Temperature"); 
    data.value = 25;  
    for(;;) { 
        data.value++;  
        xQueueSend(xSensorQueue, &data, 0); 
        vTaskDelay(pdMS_TO_TICKS(1000)); // 1 second delay 
    }
    } 
void vLightSensorTask(void *pvParameters) { 
    SensorData_t data; 
    strcpy(data.source, "Light"); 
    data.value = 800;  
    for(;;) { 
        data.value -= 5;  
        xQueueSend(xSensorQueue, &data, 0); 
        vTaskDelay(pdMS_TO_TICKS(2000));  
    } 
} 
void vReceiverTask(void *pvParameters) { 
    SensorData_t receivedData; 
    for(;;) { 
        if(xQueueReceive(xSensorQueue, &receivedData, portMAX_DELAY) == pdPASS) 
            Serial.print("[Time: "); 
            Serial.print(millis()); 
            Serial.print(" ms] Received: "); 
            Serial.print(receivedData.source); 
            Serial.print(" | Value: "); 
            Serial.println(receivedData.value); 
        } 
    } 
