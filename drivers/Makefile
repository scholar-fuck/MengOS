####################################################


####################################################

# /drivers 子目录 Makefile



# 编译标志
CFLAGS = -nostdlib -nostartfiles -ffreestanding -fno-builtin \
         -Wall -Wextra -O2 \
         -march=rv64gc \
         -Iincludes

ASFLAGS = -march=rv64imafdc

# 源文件（包括汇编和 C 文件）

#SRCS = ./uart/serial.c ./uart/uart.c
#ASMS = 

# 对象文件
#OBJS = $(SRCS:.c=.o) $(ASMS:.S=.o)


C_SRCS := $(shell find . -name "*.c")
ASM_SRCS := $(shell find . -name "*.S")

# 转换为目标文件
C_OBJS := $(C_SRCS:.c=.o)
ASM_OBJS := $(ASM_SRCS:.S=.o)
OBJS := $(C_OBJS) $(ASM_OBJS)

# 目标：生成架构对象文件
all: drivers.o

drivers.o: $(OBJS)
	$(LD) -r -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(AS) $(ASFLAGS) -c $< -o $@

# 清理
clean:
	find . -name "*.o" -type f -delete
	rm -f drivers.o

.PHONY: all clean