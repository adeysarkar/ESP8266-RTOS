/* 
 * ESP8266 LED Blink with WiFi and TCP Server
 * Modular Architecture
 * Author: ADS
 * Date: 2026-04-03
 * 
 * Modules:
 * - LED: GPIO LED blinking task
 * - WiFi: WiFi connection and event handling
 * - TCP: TCP server with client handling
 * - UART: Serial communication at 115200 baud
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_common.h"
#include "esp_system.h"

#include "led.h"
#include "wifi.h"
#include "tcp.h"
#include "uart_init.h"

// RF calibration sector - required by RTOS SDK
uint32_t user_rf_cal_sector_set(void) {
    return 251;  // Use sector 251 for RF calibration
}

/**
 * User initialization - RTOS SDK entry point
 * Initializes hardware and creates all tasks
 */
void user_init(void) {
    // Small delay to allow bootloader output to finish
    vTaskDelay(100 / portTICK_RATE_MS);
    
    // Configure UART to 115200 baud
    uart_init_115200();
    
    // Small delay after baud rate change
    vTaskDelay(100 / portTICK_RATE_MS);

    // Initialize WiFi
    wifi_init();

    // Small delay after WiFi initialization
    vTaskDelay(100 / portTICK_RATE_MS);
    
    printf("\n\n=== ESP8266 LED Blink with WiFi and TCP Server ===\n");
    printf("System initialized. Creating tasks...\n");
    
    // Create LED blink task
    xTaskCreate(led_blink_task, "led_blink", 2048, NULL, 5, NULL);
    printf("LED task created\n");

    // Create TCP server task
    xTaskCreate(tcp_server_task, "tcp_server", 4096, NULL, 2, NULL);
    printf("TCP server task created\n");
}
