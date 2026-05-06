/* 
 * Develop Led blink using RTOS tasks 
 * Author: ADS
 * Date: 2026-04-03
 */

#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gpio.h"
#include "esp_common.h"
#include "esp_system.h"
// #include "lwip/ip_addr.h"
#include "esp_wifi.h"
#include "uart.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"

#define PORT 8080
#define LED_PIN 2
#define WIFI_SSID "Bony"
#define WIFI_PASS "Advik2024@jiyu"

// Event Handler for Wi-Fi events
void wifi_event_handler(System_Event_t *event) 
{
    switch (event->event_id) {
        case EVENT_STAMODE_CONNECTED:
            printf("Connected to AP\n");
            //esp_wifi_connect();
            break;
        case EVENT_STAMODE_GOT_IP:
            printf("Connected to Wi-Fi! IP Address: %s\n", ipaddr_ntoa(&event->event_info.got_ip.ip));
            break;
        case EVENT_STAMODE_DISCONNECTED:
            printf("Disconnected from Wi-Fi, retrying...\n");
            wifi_station_connect();
            break;
        default:
            break;
    }
}

// Wifi Init
void wifi_init(void)
{
    // Initialize Wi-Fi
    wifi_set_opmode(STATION_MODE);
    
    // Configure Wi-Fi connection
    struct station_config config;
    memset(&config, 0, sizeof(config));
    strncpy((char *)config.ssid, WIFI_SSID, sizeof(config.ssid) - 1);
    strncpy((char *)config.password, WIFI_PASS, sizeof(config.password) - 1);
    
    wifi_station_set_config(&config);
    
    // Register event handler
    wifi_set_event_handler_cb(wifi_event_handler);
    
    // Connect to Wi-Fi
    wifi_station_connect();
}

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
          vTaskDelay(500 / portTICK_RATE_MS);
        
        GPIO_OUTPUT_SET(LED_PIN, 0);  // Set GPIO low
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

int handle_string(char *str, int len, char *out) {
    // String handling with filter for alphabets and spaces
    // Returns 1 if data is ready (complete line received), 0 otherwise
    static int out_index = 0;
    int data_ready = 0;
    
    for (int i = 0; i < len; i++) {
        char c = str[i];
        
        if (c == '\n' || c == '\r') {
            // Handle newline or carriage return
            if (out_index > 0) {        // Only process if there's content
                out[out_index] = '\0';  // Null-terminate the output string
                data_ready = 1;         // Set flag to indicate data is ready
            }
            out_index = 0; // Reset the output index
        }
        else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == ' ') {
            // Accept only alphabets (a-z, A-Z) and spaces
            out[out_index++] = c;
        }
        // Ignore all other characters (numbers, special chars, etc.)
    }
    
    return data_ready;  // Return whether data is ready
}

void tcp_client_task(void *pvParameter) {
    // TCP client with data ready flag
    char buffer[128], cmd_buffer[128];
    int client_socket = (int)pvParameter;

    while(1) {
        // Read data from server
        int bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read > 0) {
            int data_ready = handle_string(buffer, bytes_read, cmd_buffer);
            
            // Check if data is ready (newline was received with valid content)
            if (data_ready) {
                printf("Data is ready for processing: %s\n", cmd_buffer);
            }
        }
        else {
            printf("Server closed connection\n");
            break;
        }
    }
    close(client_socket);
    vTaskDelete(NULL);   // delete itself
}

void tcp_server_task(void *pvParameter) {
    // Placeholder for TCP server implementation
    int server_socket, client_socket;
    struct sockaddr_in t_server_addr, t_client_addr;
    socklen_t addr_len = sizeof(t_client_addr);

    // Configure GPIO2 pin mux
    PIN_FUNC_SELECT(GPIO_PIN_REG(LED_PIN), 0);  // Set to GPIO function
    
    // Configure GPIO2 as output
    GPIO_AS_OUTPUT(GPIO_Pin_2);
    
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        printf("Failed to create socket\n");
        vTaskDelete(NULL);
        return;
    }

    t_server_addr.sin_family = AF_INET;
    t_server_addr.sin_port = htons(PORT);
    t_server_addr.sin_addr.s_addr = INADDR_ANY;
    bind(server_socket, (struct sockaddr *)&t_server_addr, sizeof(t_server_addr));
    listen(server_socket, 5);
    printf("TCP server started on port %d\n", PORT);

    while (1) {
        // Implement TCP server logic here
        client_socket = accept(server_socket, (struct sockaddr *)&t_client_addr, &addr_len);
        if (client_socket < 0) {
            printf("Failed to accept client\n");
            continue;
        }
        else {
            printf("Client connected: %s\n", inet_ntoa(t_client_addr.sin_addr));
        }
        
        // Client handling logic
        xTaskCreate(tcp_client_task, "tcp_client", 2048, (void *)client_socket, 2, NULL);
    }
}

// User initialization - RTOS SDK entry point
void user_init(void) {
    // Small delay to allow bootloader output to finish
    vTaskDelay(100 / portTICK_RATE_MS);
    
    // Configure UART to 115200 baud
    uart_init_115200();
    
    // Small delay after baud rate change
    vTaskDelay(100 / portTICK_RATE_MS);

    wifi_init();

    // Small delay after baud rate change
    vTaskDelay(100 / portTICK_RATE_MS);
    
    printf("\n\n=== ESP8266 LED Blink RTOS ===\n");
    printf("Initializing LED blink task...\n");
    // Create LED blink task
    xTaskCreate(led_blink_task, "led_blink", 2048, NULL, 5, NULL);

    xTaskCreate(tcp_server_task, "tcp_server", 4096, NULL, 2, NULL);
}
