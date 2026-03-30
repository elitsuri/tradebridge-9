CC = gcc
CFLAGS = -Wall -O2
LIBS = -lmicrohttpd -lpq

all: server

server: main.c
	$(CC) $(CFLAGS) -o server main.c $(LIBS)

clean:
	rm -f server
