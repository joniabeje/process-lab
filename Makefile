# Makefile for Lab 2 - main3.c
CC = gcc
CFLAGS = -Wall -Wextra -O2

# default target
all: my3proc

# build rule
my3proc: main3.c
	$(CC) $(CFLAGS) -o my3proc main3.c

# remove compiled artifacts
clean:
	rm -f my3proc