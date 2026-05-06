#ifndef TCP_H
#define TCP_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define PORT 8080

/**
 * Handle incoming string data
 * Filters alphabets and spaces only
 * Returns 1 if complete line received, 0 otherwise
 */
int handle_string(char *str, int len, char *out);

/**
 * TCP client task
 * Handles individual client connections
 */
void tcp_client_task(void *pvParameter);

/**
 * TCP server task
 * Main TCP server that accepts connections
 */
void tcp_server_task(void *pvParameter);

#endif // TCP_H
