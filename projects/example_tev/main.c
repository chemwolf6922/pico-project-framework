#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "pico/stdlib.h"
#include "tev.h"
#include "tev_irq_injector.h"

#define INPUT_PIN 2
#define DEBOUNCE_MS 100

static tev_irq_injector_handle_t injector;
static tev_irq_handle_t gpio_irq_handle;

static void gpio_irq_handler(uint gpio, uint32_t events)
{
    static uint32_t last_edge_ms;
    if (gpio != INPUT_PIN || !(events & GPIO_IRQ_EDGE_FALL))
        return;

    uint32_t now_ms = to_ms_since_boot(get_absolute_time());
    if (last_edge_ms == 0 || now_ms - last_edge_ms >= DEBOUNCE_MS)
        tev_irq_injector_inject(injector, gpio_irq_handle);
    last_edge_ms = now_ms;
}

static void on_gpio_interrupt(void *context)
{
    (void)context;
    puts("interrupt!");
}

static void tev_task(void *context)
{
    (void)context;
    tev_handle_t tev = tev_create_ctx();
    if (!tev)
        panic("Failed to create event loop");

    injector = tev_irq_injector_new(tev, 10);
    gpio_irq_handle = tev_irq_injector_set_irq_handler(injector, on_gpio_interrupt, NULL);
    if (!gpio_irq_handle)
        panic("Failed to register GPIO handler");

    gpio_init(INPUT_PIN);
    gpio_set_dir(INPUT_PIN, GPIO_IN);
    gpio_pull_up(INPUT_PIN);
    gpio_set_irq_enabled_with_callback(INPUT_PIN, GPIO_IRQ_EDGE_FALL, true, gpio_irq_handler);
    tev_main_loop(tev);

    gpio_set_irq_enabled(INPUT_PIN, GPIO_IRQ_EDGE_FALL, false);
    tev_irq_injector_free(injector);
    tev_free_ctx(tev);
    vTaskDelete(NULL);
}

int main(void)
{
    stdio_init_all();
    if (xTaskCreate(tev_task, "TEV", 2048, NULL, 1, NULL) == pdPASS)
    {
        vTaskStartScheduler();
    }
    panic("Failed to start FreeRTOS");
}