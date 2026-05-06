#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"
#include "tcp.h"

/**
 * Handle incoming string data
 * Filters alphabets and spaces only
 * Returns 1 if complete line received, 0 otherwise
 */
int handle_string(char *str, int len, char *out) {
    static int out_index = 0;
    int data_ready = 0;
    
    for (int i = 0; i < len; i++) {
        char c = str[i];
        
        if (c == '\n' || c == '\r') {
            // Handle newline or carriage return
            if (out_index > 0) {        // Only process if there's content
                out[out_index] = '\0';  // Null-terminate the output string
                printf("Received from server: %s\n", out);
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

/**
 * TCP client task - handles individual client connections
 */
void tcp_client_task(void *pvParameter) {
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

/**
 * TCP server task - main TCP server that accepts connections
 */
void tcp_server_task(void *pvParameter) {
    int server_socket, client_socket;
    struct sockaddr_in t_server_addr, t_client_addr;
    socklen_t addr_len = sizeof(t_client_addr);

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
        // Accept client connections
        client_socket = accept(server_socket, (struct sockaddr *)&t_client_addr, &addr_len);
        if (client_socket < 0) {
            printf("Failed to accept client\n");
            continue;
        }
        else {
            printf("Client connected: %s\n", inet_ntoa(t_client_addr.sin_addr));
        }
        
        // Create task for client handling
        xTaskCreate(tcp_client_task, "tcp_client", 2048, (void *)client_socket, 2, NULL);
    }
}
