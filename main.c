#include "atmel_start.h"
#include "hal_gpio.h"

#define LED_PIN   PIN_PA15

int main(void)
{
    system_init();

    gpio_set_pin_direction(LED_PIN, GPIO_DIRECTION_OUT);
    gpio_set_pin_level(LED_PIN, true);

    while (1)
    {
        gpio_toggle_pin_level(LED_PIN);
        delay_ms(300);
    }
}   