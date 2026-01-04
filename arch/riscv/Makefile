# arch/riscv 子目录 Makefile


# 编译标志
CFLAGS = -nostdlib -nostartfiles -ffreestanding -fno-builtin \
         -Wall -Wextra -O2 \
         -march=rv64gc \
         -Iincludes

ASFLAGS = -march=rv64imafdc -Iincludes -I../drivers -I../kernel -I../mm

# 源文件（包括汇编和 C 文件）
#SRCS = ./kernel/trap.c ./kernel/plic.c ./kernel/mm.c ./kernel/smp.c
#ASMS = boot.S

# 对象文件
#OBJS = $(SRCS:.c=.o) $(ASMS:.S=.o)

C_SRCS := $(shell find . -name "*.c")
ASM_SRCS := boot.S

# 转换为目标文件
C_OBJS := $(C_SRCS:.c=.o)
ASM_OBJS := $(ASM_SRCS:.S=.o)
OBJS := $(C_OBJS) $(ASM_OBJS)

# 目标：生成架构对象文件
all: riscv.o

riscv.o: $(OBJS)
	$(LD) -r -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(AS) $(ASFLAGS) -c $< -o $@

# 清理
clean:
	find . -name "*.o" -type f -delete
	rm -f riscv.o

.PHONY: all clean