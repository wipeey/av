CFLAGS= -Wall -Wextra

av: main.c
	gcc $(CFLAGS) main.c -o av -lcrypto

clean:
	rm -f av

.PHONY: clean
