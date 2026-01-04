#ifndef _UART_REG_H
#define _UART_REG_H

#include "../../include/data_type.h"

/*=============================================
 * 16550 UART 寄存器定义
 * 适用于QEMU virt机器
 *============================================*/
#define UART_BASE 0x10000000ULL

/* 寄存器偏移（相对于UART基地址）*/
#define UART_RBR     0   /* Receiver Buffer Register (DLAB=0时) */
#define UART_THR     0   /* Transmitter Holding Register (DLAB=0时) */
#define UART_DLL     0   /* Divisor Latch LSB (DLAB=1时) */
#define UART_DLM     1   /* Divisor Latch MSB (DLAB=1时) */
#define UART_IER     1   /* Interrupt Enable Register */
#define UART_IIR     2   /* Interrupt Identification Register */
#define UART_FCR     2   /* FIFO Control Register */
#define UART_LCR     3   /* Line Control Register */
#define UART_MCR     4   /* Modem Control Register */
#define UART_LSR     5   /* Line Status Register */
#define UART_MSR     6   /* Modem Status Register */
#define UART_SCR     7   /* Scratch Register */

/* 线路控制寄存器 (LCR) 位定义 */
#define UART_LCR_DLAB   0x80  /* Divisor Latch Access Bit */
#define UART_LCR_BCB    0x40  /* Break Control Bit */
#define UART_LCR_SPB    0x20  /* Stick Parity Bit */
#define UART_LCR_EPS    0x10  /* Even Parity Select */
#define UART_LCR_PEN    0x08  /* Parity Enable */
#define UART_LCR_STB    0x04  /* Stop Bits (0=1bit, 1=1.5或2bits) */
#define UART_LCR_WLS    0x03  /* Word Length Select mask */
#define UART_LCR_WLS_5  0x00  /* 5 bits */
#define UART_LCR_WLS_6  0x01  /* 6 bits */
#define UART_LCR_WLS_7  0x02  /* 7 bits */
#define UART_LCR_WLS_8  0x03  /* 8 bits */

/* 线路状态寄存器 (LSR) 位定义 */
#define UART_LSR_DR     0x01  /* Data Ready */
#define UART_LSR_OE     0x02  /* Overrun Error */
#define UART_LSR_PE     0x04  /* Parity Error */
#define UART_LSR_FE     0x08  /* Framing Error */
#define UART_LSR_BI     0x10  /* Break Interrupt */
#define UART_LSR_THRE   0x20  /* Transmitter Holding Register Empty */
#define UART_LSR_TEMT   0x40  /* Transmitter Empty */
#define UART_LSR_ERF    0x80  /* Error in RCVR FIFO */

/* 中断使能寄存器 (IER) 位定义 */
#define UART_IER_ERBFI  0x01  /* Enable Received Data Available Interrupt */
#define UART_IER_ETBEI  0x02  /* Enable Transmitter Holding Register Empty Interrupt */
#define UART_IER_ELSI   0x04  /* Enable Receiver Line Status Interrupt */
#define UART_IER_EDSSI  0x08  /* Enable Modem Status Interrupt */

/* FIFO控制寄存器 (FCR) 位定义 */
#define UART_FCR_FIFOE  0x01  /* FIFO Enable */
#define UART_FCR_RCVRFR 0x02  /* Receiver FIFO Reset */
#define UART_FCR_XMITFR 0x04  /* Transmitter FIFO Reset */
#define UART_FCR_DMA    0x08  /* DMA Mode Select */
#define UART_FCR_RTL    0xC0  /* Receiver Trigger Level mask */
#define UART_FCR_RTL_1  0x00  /* 1 byte */
#define UART_FCR_RTL_4  0x40  /* 4 bytes */
#define UART_FCR_RTL_8  0x80  /* 8 bytes */
#define UART_FCR_RTL_14 0xC0  /* 14 bytes */

/* Modem控制寄存器 (MCR) 位定义 */
#define UART_MCR_DTR    0x01  /* Data Terminal Ready */
#define UART_MCR_RTS    0x02  /* Request To Send */
#define UART_MCR_OUT1   0x04  /* User-defined OUT1 */
#define UART_MCR_OUT2   0x08  /* User-defined OUT2 (常用来使能中断) */
#define UART_MCR_LOOP   0x10  /* Loopback mode */

/* 波特率除数定义（假设输入时钟3.6864MHz） */
#define UART_BAUD_115200    1   /* 115200 bps: 3686400/(16*115200)=2 */
#define UART_BAUD_57600     2   /* 57600 bps */
#define UART_BAUD_38400     3   /* 38400 bps */
#define UART_BAUD_19200     6   /* 19200 bps */
#define UART_BAUD_9600      12  /* 9600 bps */

#endif /* _UART_REG_H */