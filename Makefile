PRJ_DIR = ./BittyPittyRenderer/

ASM = nasm
ASM_FLAGS = -f elf64

CC = gcc
C_FLAGS = -no-pie -lm

TARGET = app

ASM_SRC = ./BittyPittyRenderer/src/implementations/stringLib.asm
SRC = $(wildcard ./BittyPittyRenderer/src/*.c) $(wildcard ./BittyPittyRenderer/src/implementations/*.c)

OBJS = ./objs/stringLib.o

all: $(TARGET)

clean:
	rm -f $(TARGET) $(wildcard ./objs/*.o)

run: $(TARGET)
	./$(TARGET)

rundel: clean all
	./$(TARGET)
	rm -f $(OBJS) $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(C_FLAGS) $(OBJS) $(SRC) -o $(TARGET)

$(OBJS):
	$(ASM) $(ASM_FLAGS) $(ASM_SRC) -o $(OBJS)

lib:
	$(ASM) $(ASM_FLAGS) $(ASM_SRC) -o ./objs/stringLib.o && \
	$(CC) -c $(C_FLAGS) ./BittyPittyRenderer/src/implementations/rasterizer.c -o ./objs/rasterizer.o && \
	$(CC) -c $(C_FLAGS) ./BittyPittyRenderer/src/implementations/windowManager.c -o ./objs/windowManager.o
	
	ar rcs ./lib/BittyPittyRenderer.a ./objs/rasterizer.o ./objs/windowManager.o ./objs/stringLib.o

.PHONY: all clean run rundel lib
