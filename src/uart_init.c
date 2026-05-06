#include "uart_init.h"
#include "esp_common.h"
#include "esp_system.h"

/**
 * Configure UART0 baud rate to 115200
 * ESP8266 RTOS SDK specific implementation
 */
void uart_init_115200(void) {
    // UART0 register addresses
    #define UART0_BASE 0x60000000
    #define UART0_CLKDIV (UART0_BASE + 0x14)
    
    // Set baud rate: 80MHz / (16 * 115200) ≈ 43.4
    // Write as fixed point: 43.4 = 43 + 6/10 = 0x2B6
    *(volatile uint32_t *)(UART0_CLKDIV) = 0x2B6;
}
