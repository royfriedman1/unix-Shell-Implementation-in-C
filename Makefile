CC = gcc
CFLAGS = -Wall -g

all: hw1shell

hw1shell: main.o
	$(CC) $(CFLAGS) main.o -o hw1shell

main.o: main.c hw1shell.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f hw1shell *.o
