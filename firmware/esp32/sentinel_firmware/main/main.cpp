#include <cstdint>
#include "SensorSample.hpp"
#include "SignalProcessor.hpp"
#include <cstdio>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

QueueHandle_t sensorQueue;

void AcquisitionTask(void* pvParameters)
{
    SensorSample sample{};

    while (true)
    {
        sample.timestamp += 1000;
        sample.ax = 0.12f;
        sample.ay = 0.05f;
        sample.az = 9.82f;
        sample.temperature = 25.5f;
        sample.current = 0.8f;

        if (xQueueSend(sensorQueue, &sample, 0) == pdPASS)
        {
            printf("Echantillon envoye\n");
        }
        else
        {
            printf("Queue pleine\n");
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


void ProcessingTask(void* pvParameters){
    SensorSample ReceivedSample{};
    while(true) {
    if (xQueueReceive(sensorQueue, &ReceivedSample, portMAX_DELAY) == pdPASS){
        printf("Température : %.2f C\n",ReceivedSample.temperature);
        printf("Courant : %.2f A\n",ReceivedSample.current);
    }
}
}


extern "C" void app_main(void)
{
    sensorQueue = xQueueCreate(10, sizeof(SensorSample));

    if (sensorQueue == nullptr)
    {
        printf("Erreur de creation de la queue\n");
        return;
    }

    if (xTaskCreate(AcquisitionTask, "Acquisition",
                    4096, nullptr, 3, nullptr) != pdPASS)
    {
        printf("Erreur de creation de la tache\n");
    }
    if (xTaskCreate(ProcessingTask,"Processing",4096,nullptr, 2, nullptr)!= pdPASS){
        printf("Erreur de création du Processus");
    }
}
