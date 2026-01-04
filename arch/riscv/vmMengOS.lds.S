/*********************************************
*定义MengOS 内核镜像的内存布局
**********************************************/

/* 内存布局示意图
低地址 (0x80000000)                          高地址 (虚拟地址空间上限, 如 0xFFFFFFFF_FFFFFFFF)
+-------------------+ <--- _text (引导代码起始)
|   .head.text      |  (引导代码, 如 boot.S 的 .text.entry)
+-------------------+ <--- _stext (主代码起始)
|     .text         |  (内核主代码)
+-------------------+ <--- _etext
|    .rodata        |  (只读数据)
+-------------------+ <--- _erodata
|     .data         |  (已初始化数据)
+-------------------+ <--- _edata
|     .bss          |  (未初始化数据, 包括 .bss.stack)
|     (栈预留)      |  <--- __stack_top (栈顶, 向下增长)
+-------------------+ <--- __bss_end
|                   |  <--- _end (内核映像结束)
+-------------------+ <--- 堆起始 (动态向上增长)
|     堆 (Heap)     |  (运行时分配, 如 malloc)
+-------------------+
|                   |
|  未使用内存       |
+-------------------+
|     栈 (Stack)    |  (从高地址向下增长, boot.S 定义)
+-------------------+ <--- __stack_top_virt (虚拟栈顶, 0xFFFFFFFF_00000000 + __stack_top)
高地址

*/
/********************************************
* *(.text .text.* .gnu.linkonce.t.*)
* *(xxx),从所有输入文件(.o)中提取符合条件的节(section)并合并到输出文件中
*
********************************************/
/* 定义宏*/
#define TEXT_OFFSET 0x80000000
#define TEXT_TEXT  *(.text .text.* .gnu.linkonce.t.*)
#define RO_DATA    *(.rodata .rodata.* .gnu.linkonce.r.*)
#define DATA_DATA  *(.data .data.* .gnu.linkonce.d.*)

/* 指定目标架构为RISC-V */
OUTPUT_ARCH(riscv)
/* 定义程序入口点为 _start符号, 连接器 */
ENTRY(_start)


/*
*_text = .;  定义文本段起始地址, .代表链接器当前处理的地址位置
*_stext = .; 定义主代码段起始地址
*
*/
SECTIONS
{    
    . = TEXT_OFFSET;  /* 设置起始地址 */
    
    /* 引导代码段 */
    .text.entry : {
        *(.text.entry)      /* boot.S中的_start */
    }    

    /* 主代码段 */
    .text : ALIGN(8) {
        _stext = .;
        TEXT_TEXT
        _etext = .;
    }
    
    /* 只读数据 */
    .rodata : ALIGN(8) {
        _rodata = .;
        RO_DATA
        _erodata = .;
    }
    
    /* 数据段 */
    .data : ALIGN(8) {
        _sdata = .;
        DATA_DATA
        _edata = .;
    }
    
    /* BSS段 - 未初始化数据 */
    .bss : ALIGN(16) {
        __bss_start = .;
        *(.bss .bss.* .gnu.linkonce.b.*)
        __bss_end = .;
    }

    /** 栈空间 动态分配，从_stack_top开始向下增长,在boot.S 中 .bss.stack中预留 */

    /** 堆空间 动态分配，从_end开始向上增长 */


    /* 内核结束地址 */    
    _end = .;
}