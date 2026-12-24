CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -Werror -fsanitize=address,undefined -g

C-Program-Phonebook: C-Program-Phonebook.c
	$(CC) $(CFLAGS) -o $@ $< -lm

.PHONY: test clean
test: C-Program-Phonebook
	./test.sh

clean:
	rm -f C-Program-Phonebook
