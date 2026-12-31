CFLAGS= -Wall -Wextra -Iinclude src/*.c

av: src/*.c
	gcc $(CFLAGS) -o av -lcrypto

clean:
	rm -f av

.PHONY: clean
