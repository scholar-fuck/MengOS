












# /lib 子目录 Makefile



# 编译标志
CFLAGS = -nostdlib -nostartfiles -ffreestanding -fno-builtin \
         -Wall -Wextra -O2 \
         -march=rv64gc \
         -Iincludes

ASFLAGS = -march=rv64imafdc

# 源文件（包括汇编和 C 文件）
#SRCS = trap.c plic.c mmu.c
SRCS = 
ASMS = 

# 对象文件
OBJS = $(SRCS:.c=.o) $(ASMS:.S=.o)

# 目标：生成架构对象文件
all: lib.o

lib.o: $(OBJS)
	$(LD) -r -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(AS) $(ASFLAGS) -c $< -o $@

# 清理
clean:
	rm -f *.o

.PHONY: all clean