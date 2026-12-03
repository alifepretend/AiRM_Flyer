#include "Debug.h"

#ifdef DEBUG
#include <stdio.h>
#include <stdarg.h>
#include "pico/stdlib.h"
#include "hardware/timer.h"

#if DEBUG_USE_WOKWI
    #include "pico/stdio_uart.h"
#else
    #include "pico/stdio_usb.h"
#endif

void Debug_init(void) {
#if DEBUG_USE_WOKWI
    stdio_uart_init_full(DEBUG_UART_ID, DEBUG_UART_BAUD, DEBUG_UART_TX, DEBUG_UART_RX);
    printf("[DEBUG] UART iniciada em GP%d(TX)/GP%d(RX) @ %d bps\n",
           DEBUG_UART_TX, DEBUG_UART_RX, DEBUG_UART_BAUD);
#else
    stdio_usb_init();

    // Espera até 2 s pelo monitor serial sem travar a placa se ligada só na fonte
    uint64_t start = time_us_64();
    while (!stdio_usb_connected() && (time_us_64() - start < 2000000ULL)) {
        sleep_ms(10);
    }
    printf("[DEBUG] USB Serial iniciada\n");
#endif
}

void Debug_printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    printf("[%llu ms] \n", time_us_64() / 1000ULL);
    vprintf(fmt, args);

    va_end(args);
}
#endif