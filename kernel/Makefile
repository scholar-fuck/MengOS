# kernel 子目录 Makefile

# 编译标志
CFLAGS = -nostdlib -nostartfiles -ffreestanding -fno-builtin \
         -Wall -Wextra -O2 \
         -march=rv64gc \
         -Iincludes -I./include -I../mm/include -I../drivers/uart/include

ASFLAGS = -march=rv64imafdc

# 源文件（假设 kernel/ 下有这些文件，实际根据需要调整）
SRCS = main.c
ASMS = 

# 对象文件
OBJS = $(SRCS:.c=.o) $(ASMS:.S=.o)

#####################
#$@: 目标文件
#$^: 所有依赖文件, 空格分隔且去重;常用于链接阶段,因为链接时需要所有依赖文件.
#$<: 第一个依赖文件, 常用于编译阶段, 因为编译时每次只处理一个源文件.
#
#####################
# 目标：生成内核对象文件
all: kernel.o

kernel.o: $(OBJS)
	$(LD) -r -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(AS) $(ASFLAGS) -c $< -o $@

# 清理
clean:
	rm -f *.o
.PHONY: all clean