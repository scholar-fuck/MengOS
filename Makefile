# Makefile for MengOS Kernel






ARCH            ?= riscv
CROSS_COMPILE   ?= riscv64-buildroot-linux-gnu-

CC = $(CROSS_COMPILE)gcc
LD = $(CROSS_COMPILE)ld
AS = $(CROSS_COMPILE)as
OBJCOPY = $(CROSS_COMPILE)objcopy
OBJDUMP = $(CROSS_COMPILE)objdump
GDB = $(CROSS_COMPILE)gdb



INCLUDES = -I. -Iarch/riscv/include  # 示例，实际根据需要调整

LINKER_SCRIPT_SRC = arch/riscv/vmMengOS.lds.S
LINKER_SCRIPT     = .tmp_vmlinux.lds

# 预处理链接脚本
$(LINKER_SCRIPT): $(LINKER_SCRIPT_SRC)
	$(CC) -E -P -x c $(INCLUDES) -D__LINKER__ $< -o $@

# 递归进入子目录
KBUILD_DIRS := kernel arch/riscv drivers
# 自动生成 KBUILD_LIBS：假设每个子目录输出一个同名 .o 文件（如 kernel/kernel.o）
KBUILD_LIBS := $(foreach dir, $(KBUILD_DIRS), $(dir)/$(notdir $(dir)).o)

.PHONY: all $(KBUILD_DIRS) clean
all: vmMengOS

#目标成果物vmMengOS
vmMengOS: $(KBUILD_DIRS) $(LINKER_SCRIPT)
	$(LD) -T $(LINKER_SCRIPT) -o $@ \
		--start-group $(KBUILD_LIBS) --end-group

# 递归进入子目录规则
$(KBUILD_DIRS):
	$(MAKE) -C $@ CROSS_COMPILE=$(CROSS_COMPILE) CC=$(CC) LD=$(LD) AS=$(AS)

# 清理规则
clean:
	for dir in $(KBUILD_DIRS); do \
        $(MAKE) -C $$dir clean; \
    done
	rm -f vmMengOS $(LINKER_SCRIPT)




