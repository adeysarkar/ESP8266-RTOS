#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio.h"
#include "led.h"
#include "esp_common.h"
#include "esp_system.h"

/**
 * LED blink task - blinks LED on GPIO2
 */
void led_blink_task(void *pvParameter) {
    // Configure GPIO2 pin mux
    PIN_FUNC_SELECT(GPIO_PIN_REG(LED_PIN), 0);  // Set to GPIO function
    
    // Configure GPIO2 as output
    GPIO_AS_OUTPUT(GPIO_Pin_2);

    printf("LED task started!\n");

    // Blink LED
    while (1) {
        GPIO_OUTPUT_SET(LED_PIN, 1);  // Set GPIO high
        vTaskDelay(500 / portTICK_RATE_MS);
        
        GPIO_OUTPUT_SET(LED_PIN, 0);  // Set GPIO low
        vTaskDelay(500 / portTICK_RATE_MS);
    }
}
