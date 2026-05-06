#include <stdio.h>
#include <string.h>
#include "esp_common.h"
#include "esp_system.h"
#include "wifi.h"

/**
 * WiFi event handler - handles WiFi connection events
 */
void wifi_event_handler(System_Event_t *event) 
{
    switch (event->event_id) {
        case EVENT_STAMODE_CONNECTED:
            printf("Connected to AP\n");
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

/**
 * Initialize WiFi in station mode
 */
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
