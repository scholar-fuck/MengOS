#include "../../include/data_type.h"
#include "../include/printk.h"
#include "../include/uart_reg.h"

#define UART_BASE 0x10000000ULL

static volatile u8* uart = (volatile u8*)UART_BASE;

// 等待发送缓冲区空
static void uart_wait_tx(void) {
    while (!(uart[UART_LSR] & UART_LSR_THRE));  // 等待THRE位
}

// 发送单个字符
void uart_putc(char c) {
    uart_wait_tx();
    uart[UART_RBR] = c;
    if (c == '\n') {  // 自动添加回车
        uart_wait_tx();
        uart[UART_RBR] = '\r';
    }
}

// 发送字符串
void uart_puts(const char *str) {
    while (*str) {
        uart_putc(*str++);
    }
}

// 简单的printk实现（支持%d %x %s）
void printk(const char *fmt, ...) {
    // 简化版，只支持字符串
    uart_puts(fmt);
}

// 带颜色的输出（QEMU支持ANSI颜色）
void printk_color(const char *color_code, const char *fmt, ...) {
    uart_puts(color_code);  // 例如 "\033[32m" 绿色
    uart_puts(fmt);
    uart_puts("\033[0m");   // 重置颜色
}