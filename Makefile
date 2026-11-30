CC = gcc

CFLAGS = -std=c99 -Wall -Wextra  $(shell pkg-config --cflags gtk4)
CFLAGS_DEBUG = $(CFLAGS) -g -fsanitize=address,undefined

LIBS = $(shell pkg-config --libs gtk4)

build: main.c
	$(CC) $(CFLAGS) main.c -o main $(LIBS)

debug: main.c
	$(CC) $(CFLAGS_DEBUG) main.c -o main $(LIBS)

clean:
	rm -f main

.PHONY: build debug clean
