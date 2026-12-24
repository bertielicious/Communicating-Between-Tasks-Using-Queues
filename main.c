/*Suppose:

Task ONE reads a temperature sensor.
Task TWO displays the temperature.

How does Task ONE send information to Task TWO?

One solution is a FreeRTOS queue.

A queue provides a thread-safe way to pass data between tasks.

Data is copied into the queue and retrieved by a receiving task.

Complete main.c using a queue

This example uses two tasks:

Producer: Generates an integer each second.

Consumer: Receives and prints that integer.

Output:
Produced: 1
Consumed: 1
I (245) main_task: Returned from app_main()
Produced: 2
Consumed: 2
Produced: 3
Consumed: 3
Produced: 4
Consumed: 4
Produced: 5
Consumed: 5
Produced: 6
Consumed: 6
Produced: 7
Consumed: 7
Produced: 8
Consumed: 8
Produced: 9
Consumed: 9
Produced: 10
Consumed: 10
Produced: 11
Consumed: 11
Produced: 12
Consumed: 12
Produced: 13
Consumed: 13
Produced: 14
Consumed: 14
Produced: 15
Consumed: 15
Produced: 16
Consumed: 16
Produced: 17
Consumed: 17

Understanding xQueueCreate()
data_queue = xQueueCreate(10, sizeof(int32_t));

This creates a queue capable of holding:

10 elements
Each element is the size of an int32_t

Each queued integer occupies four bytes of data storage, in addition to the queue's management overhead.

Understanding xQueueSend()
xQueueSend(
    data_queue,
    &counter,
    pdMS_TO_TICKS(100)
);

The arguments mean:

data_queue: which queue to use.
&counter: address of the variable to copy.
pdMS_TO_TICKS(100): maximum time to wait if the queue is full.

Notice the & operator.

We pass the address of counter because xQueueSend() needs to know where to copy the data from.

Understanding xQueueReceive()

xQueueReceive(
    data_queue,
    &received_value,
    portMAX_DELAY
);

This means:

Read from data_queue.
Copy the received data into received_value.
Wait indefinitely if the queue is empty.

The consumer task is therefore blocked until data arrives.

This is more efficient than continuously checking whether new data exists.

*/


#include <stdio.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"


// Queue handle accessible to both tasks.
static QueueHandle_t data_queue = NULL;


// --------------------------------------------------
// PRODUCER TASK
// Generates numbers and sends them to the queue.
// --------------------------------------------------

static void producer_task(void *pvParameters)
{
    // Counter starts at zero.
    int32_t counter = 0;

    while (1)
    {
        counter++;

        // Send a copy of counter into the queue.
        // Wait up to 100 ms if the queue is full.
        BaseType_t result = xQueueSend(
            data_queue,
            &counter,
            pdMS_TO_TICKS(100)
        );

        if (result == pdPASS)
        {
            printf("Produced: %ld\n", (long)counter);
        }
        else
        {
            printf("Queue full!\n");
        }

        // Generate another number after one second.
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


// --------------------------------------------------
// CONSUMER TASK
// Waits for numbers arriving in the queue.
// --------------------------------------------------

static void consumer_task(void *pvParameters)
{
    int32_t received_value;

    while (1)
    {
        // Wait indefinitely until data is available.
        if (xQueueReceive(
                data_queue,
                &received_value,
                portMAX_DELAY) == pdTRUE)
        {
            printf(
                "Consumed: %ld\n",
                (long)received_value
            );
        }
    }
}


// --------------------------------------------------
// MAIN APPLICATION
// --------------------------------------------------

void app_main(void)
{
    // Create space for 10 integer values.
    data_queue = xQueueCreate(
        10,
        sizeof(int32_t)
    );

    // Make sure the queue was created.
    if (data_queue == NULL)
    {
        printf("Failed to create queue\n");
        return;
    }

    // Start producer.
    BaseType_t producer_ok = xTaskCreate(
        producer_task,
        "Producer",
        2048,
        NULL,
        2,
        NULL
    );

    // Start consumer.
    BaseType_t consumer_ok = xTaskCreate(
        consumer_task,
        "Consumer",
        2048,
        NULL,
        2,
        NULL
    );

    if (producer_ok != pdPASS ||
        consumer_ok != pdPASS)
    {
        printf("Failed to create one or more tasks\n");
    }
}