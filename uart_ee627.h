#ifndef UART_EE627_H
#define UART_EE627_H

#include <stdint.h>

// Initialize UART0 on PA1 (TX) for 9600-8-N-1.
// Pass the system clock in Hz (e.g., 16000000 for default internal oscillator).
void UART_setup(uint32_t sysclk_hz);

// Blocking send of one byte on UART0 TX.
void UART_send(uint8_t byte);

#endif // UART_EE627_H
