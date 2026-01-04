
#include "../../include/data_type.h"
#include "../include/uart_reg.h"


volatile u8* uart = (volatile u8*)UART_BASE;

/* 寄存器读写辅助函数 */
static inline u8 uart_read8(int reg) {
    return uart[reg];
}

static inline void uart_write8(int reg, u8 val) {
    uart[reg] = val;
}

void uart_early_puts(const char *str)
{
    while (*str) {
        while (!(uart[5] & 0x20)); // wait for THRE
        uart[0] = *str++;
    }
}

void uart_early_init()
{
    // Set baud rate to 115200 (assuming 3.6864MHz clock)
    uart[3] = 0x80; // LCR bit 7 set for divisor access
    uart[0] = 2;    // DLL = 2
    uart[1] = 0;    // DLM = 0
    uart[3] = 0x03; // LCR = 8N1 (8 data bits, no parity, 1 stop bit)
    uart[1] = 0x00; // IER = 0 (no interrupts)
    uart[2] = 0x07; // FCR = enable FIFO, clear RX/TX
    uart[4] = 0x0B; // MCR = RTS, DTR, OUT1, OUT2
}