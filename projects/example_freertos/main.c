#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "pico/stdlib.h"

static void hello_task(void *context)
{
    (void)context;
    for (;;)
    {
        puts("Hello");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    stdio_init_all();
    if (xTaskCreate(hello_task, "hello", 2048, NULL, 1, NULL) == pdPASS)
    {
        vTaskStartScheduler();
    }
    panic("Failed to start FreeRTOS");
}