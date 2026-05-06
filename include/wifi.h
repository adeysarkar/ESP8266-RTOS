#ifndef WIFI_H
#define WIFI_H

#include "esp_wifi.h"

#define WIFI_SSID "Bony"
#define WIFI_PASS "Advik2024@jiyu"

/**
 * WiFi event handler
 * Handles WiFi connection events
 */
void wifi_event_handler(System_Event_t *event);

/**
 * Initialize WiFi in station mode
 */
void wifi_init(void);

#endif // WIFI_H
