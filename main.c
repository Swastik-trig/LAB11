#include <stdint.h>
#include "uart_ee627.h"

static void delay_cycles(volatile uint32_t n){ while(n--){ __asm(" nop"); } }

int main(void)
{
    // 16 MHz default on TM4C123 if you didn't touch clocks
    UART_setup(16000000u);

    for(;;){
        UART_send(0x55);
        delay_cycles(1600000u); // ~100 ms at 16 MHz
        UART_send(0xAA);
        delay_cycles(1600000u);
    }
}
