#include <avr/io.h>
#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define EVEN_LED    PORTB0
#define ODD_LED     PORTB1

#define CHECK_TASK_PRIORITY     (2)
#define UPDATE_TASK_PRIORITY    (1)
#define TASK_STACK_SIZE         (240)

static void CheckNumberTask(void *pvParameters);
static void UpdateLEDsTask(void *pvParameters);

static QueueHandle_t numberQueue = NULL;

int main(void)
{
    /**********TODO #1 Configure LED pins****/
    DDRB |= (1 << EVEN_LED) | (1 << ODD_LED);
    PORTB &= ~((1 << EVEN_LED) | (1 << ODD_LED));

    /**********TODO #2 Create queue****/
    numberQueue = xQueueCreate(1, sizeof(uint8_t));

    if (numberQueue != NULL)
    {
        /**********TODO #3 Create tasks with appropriate priorities****/
        xTaskCreate(CheckNumberTask,
                    "CheckNumber",
                    TASK_STACK_SIZE,
                    NULL,
                    CHECK_TASK_PRIORITY,
                    NULL);

        xTaskCreate(UpdateLEDsTask,
                    "UpdateLEDs",
                    TASK_STACK_SIZE,
                    NULL,
                    UPDATE_TASK_PRIORITY,
                    NULL);

        vTaskStartScheduler();
    }

    while (1)
    {
    }
}

static void CheckNumberTask(void *pvParameters)
{
    uint8_t number = 1;
    uint8_t result;
    TickType_t xLastWakeTime = xTaskGetTickCount();

    (void) pvParameters;

    for (;;)
    {
        /**********TODO #4 Determine even or odd ***/
        if ((number % 2) == 0)
        {
            result = 1;
        }
        else
        {
            result = 0;
        }

        /**********TODO #5 Send result to queue***/
        xQueueSend(numberQueue, &result, portMAX_DELAY);

        number = (number % 10) + 1;

        /**********TODO #6 Maintain periodic execution (1 second) ***/
        vTaskDelayUntil(&xLastWakeTime, (1000 / portTICK_PERIOD_MS));
    }
}

static void UpdateLEDsTask(void *pvParameters)
{
    uint8_t result;

    (void) pvParameters;

    for (;;)
    {
        /**********TODO #7 Wait to receive the result from the queue, then update LEDs accordingly ***/
        if (xQueueReceive(numberQueue, &result, portMAX_DELAY) == pdPASS)
        {
            if (result == 1)
            {
                PORTB |= (1 << EVEN_LED);     /* LED1 ON  */
                PORTB &= ~(1 << ODD_LED);     /* LED2 OFF */
            }
            else
            {
                PORTB &= ~(1 << EVEN_LED);    /* LED1 OFF */
                PORTB |= (1 << ODD_LED);      /* LED2 ON  */
            }
        }
    }
}
