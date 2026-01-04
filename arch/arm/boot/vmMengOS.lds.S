/*********************************************
*定义MengOS 可执行文件的内存布局
**********************************************/

/* 定义宏*/
#define HEAD_TEXT  *(.text.boot)
#define TEXT_TEXT  *(.text .text.* .gnu.linkonce.t.*)
#define RO_DATA    *(.rodata .rodata.* .gnu.linkonce.r.*)
#define DATA_DATA  *(.data .data.* .gnu.linkonce.d.*)

OUTPUT_ARCH(aarch64)
ENTRY(_text)

SECTIONS
{
    . = TEXT_OFFSET;  /* 0x80000 */
    
    /* 引导代码在最前面 */
    .head.text : {
        _text = .;
        HEAD_TEXT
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
        *(COMMON)
        __bss_end = .;
    }
    
    /* 栈空间（我们的简化版本需要） */
    .stack : ALIGN(16) {
        __stack_start = .;
        . += 0x4000;  /* 16KB */
        __stack_end = .;
    }
    
    /* 堆空间 */
    .heap : ALIGN(16) {
        __heap_start = .;
        . += 0x10000;  /* 64KB */
        __heap_end = .;
    }
    
    /* 内核结束地址 */
    . = ALIGN(4096);
    _end = .;
}