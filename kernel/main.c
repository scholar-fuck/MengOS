

#include "../mm/include/mm.h"
#include "./include/sched.h"
#include "../drivers/include/printk.h"

int start_kernel(void)
{
    //pr_info("MengOS initializing...\n");
    printk("hello MengOS\n");
    printk_color(COLOR_GREEN, "hello MengOS\n");
    /* 初始化顺序参考Linux */
    //setup_arch();           /* 架构相关初始化 */
    //mm_init();              /* 内存管理初始化 */
    //sched_init();           /* 调度器初始化 */
    //timer_init();            /* 时钟初始化 */
    //console_init();         /* 控制台初始化 */
    
    /* 最后启动init进程 */
   // rest_init();
    
    return 0;
}