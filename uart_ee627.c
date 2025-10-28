#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "uart_ee627.h"

// Fixed UART config for this assignment
#define UART_BAUD 9600u

// Bit: UART0 on PA0/PA1; we'll use PA1 for TX. (RX is enabled too by default.)
#define UART0_EN   (1u << 0)
#define GPIOA_EN   (1u << 0)

// UART flags
#define UART_CTL_UARTEN  (1u << 0)
#define UART_CTL_TXE     (1u << 8)
#define UART_CTL_RXE     (1u << 9)
#define UART_FR_TXFF     (1u << 5)

void UART_setup(uint32_t sysclk_hz)
{
    // 1) Enable clocks to UART0 and GPIOA
    SYSCTL_RCGCUART_R |= UART0_EN;
    SYSCTL_RCGCGPIO_R |= GPIOA_EN;
    (void)SYSCTL_RCGCGPIO_R; // small delay to allow clocks to stabilize

    // 2) Disable UART0 while configuring
    UART0_CTL_R &= ~UART_CTL_UARTEN;

    // 3) Select system clock as UART clock source (default, but set explicitly)
    UART0_CC_R = 0x0; // system clock

    // 4) Compute integer & fractional baud divisors with rounding
    // BRD = sysclk / (16 * baud) = IBRD + FBRD/64
    // Compute BRD*64 with rounding: ((sysclk*64) + (16*baud)/2) / (16*baud)
    const uint32_t denom = 16u * UART_BAUD;
    const uint32_t brd_x64 = ( (sysclk_hz * 64u) + (denom / 2u) ) / denom;
    const uint32_t ibrd =  brd_x64 / 64u;
    const uint32_t fbrd =  brd_x64 - (ibrd * 64u);

    UART0_IBRD_R = ibrd;  // e.g., 104 for 16 MHz
    UART0_FBRD_R = fbrd;  // e.g., 11  for 16 MHz

    // 5) 8-bit, one stop, no parity, FIFO enabled (WLen=0b11, FEN=1)
    UART0_LCRH_R = (1u << 4) | (3u << 5); // FEN=1, WLEN=3 (8 bits), STP2=0, PEN=0

    // 6) Configure PA0/PA1 for UART (AFSEL + PCTL + DEN)
    GPIO_PORTA_AFSEL_R |= (1u << 0) | (1u << 1);
    GPIO_PORTA_DEN_R   |= (1u << 0) | (1u << 1);
    // PCTL: PA0 = U0RX (0x1), PA1 = U0TX (0x1)
    GPIO_PORTA_PCTL_R  = (GPIO_PORTA_PCTL_R & ~0x000000FFu) | 0x00000011u;

    // 7) Enable UART0, TX and RX (RX harmless if unused)
    UART0_CTL_R |= (UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE);
}

void UART_send(uint8_t byte)
{
    // Wait while TX FIFO is full
    while (UART0_FR_R & UART_FR_TXFF) { /* spin */ }
    UART0_DR_R = byte;
}
