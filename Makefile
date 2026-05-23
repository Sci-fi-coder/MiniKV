CC = gcc
CFLAGS = -Wall -Wextra -g

minikv: main.c store.c wal.c commands.c
	$(CC) $(CFLAGS) -o minikv main.c store.c wal.c commands.c

run: minikv
	./minikv

clean:
	rm -f minikv data/wal.log
