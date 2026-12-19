#include <stdio.h>
#include "pico/stdlib.h"

int main(void)
{
    stdio_init_all();
    for (;;)
    {
        puts("hello world");
        sleep_ms(1000);
    }
}