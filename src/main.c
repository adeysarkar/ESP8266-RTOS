/* 
 * Develop Led blink using RTOS tasks 
 * Author: ADS
 * Date: 2026-04-03
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio.h"
#include "esp_common.h"
#include "uart.h"

#define LED_PIN 2

// RF calibration sector - required by RTOS SDK
uint32_t user_rf_cal_sector_set(void) {
    return 251;  // Use sector 251 for RF calibration
}

// LED blink task
void led_blink_task(void *pvParameter) {
    // Configure GPIO2 pin mux
    PIN_FUNC_SELECT(GPIO_PIN_REG(LED_PIN), 0);  // Set to GPIO function
    
    // Configure GPIO2 as output
    GPIO_AS_OUTPUT(GPIO_Pin_2);

    printf("LED task started!\n");

    // Blink LED
    while (1) {
        GPIO_OUTPUT_SET(LED_PIN, 1);  // Set GPIO high
        printf("LED ON\n");
        vTaskDelay(500 / portTICK_RATE_MS);
        
        GPIO_OUTPUT_SET(LED_PIN, 0);  // Set GPIO low
        printf("LED OFF\n");
        vTaskDelay(500 / portTICK_RATE_MS);
    }
}

// Configure UART baud rate to 115200
void uart_init_115200(void) {
    // UART0 register addresses
    #define UART0_BASE 0x60000000
    #define UART0_CLKDIV (UART0_BASE + 0x14)
    
    // Set baud rate: 80MHz / (16 * 115200) ≈ 43.4
    // Write as fixed point: 43.4 = 43 + 6/10 = 0x2B6
    *(volatile uint32_t *)(UART0_CLKDIV) = 0x2B6;
}

// User initialization - RTOS SDK entry point
void user_init(void) {
    // Small delay to allow bootloader output to finish
    vTaskDelay(100 / portTICK_RATE_MS);
    
    // Configure UART to 115200 baud
    uart_init_115200();
    
    // Small delay after baud rate change
    vTaskDelay(100 / portTICK_RATE_MS);
    
    printf("\n\n=== ESP8266 LED Blink RTOS ===\n");
    printf("Initializing LED blink task...\n");
    // Create LED blink task
    xTaskCreate(led_blink_task, "led_blink", 2048, NULL, 5, NULL);
}
