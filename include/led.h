#ifndef LED_H
#define LED_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_PIN 2

/**
 * LED blink task
 * Blinks LED on GPIO2 with 500ms interval
 */
void led_blink_task(void *pvParameter);

#endif // LED_H
