CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c17 -g -fsanitize=address,undefined

# Build a single file: make run SRC=path/to/file.c
SRC ?= main.c
TARGET = $(basename $(notdir $(SRC)))

.PHONY: build run clean

build: $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: build
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o
	rm -rf *.dSYM
