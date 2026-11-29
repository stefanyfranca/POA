CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -Iinclude -O2
SRCS = src/main.c src/diff.c src/pipeline.c src/menu.c
OBJS = $(SRCS:.c=.o)
TARGET = bin/vcs_engine.exe

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin
	$(CC) $(OBJS) -o $(TARGET)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o bin/*.exe

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
