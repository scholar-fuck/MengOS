// include/printk.h
#ifndef _PRINTK_H
#define _PRINTK_H

void uart_putc(char c);
void uart_puts(const char *str);
void printk(const char *fmt, ...);
void printk_color(const char *color_code, const char *fmt, ...);

// 常用颜色宏
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_RESET   "\033[0m"

#endif