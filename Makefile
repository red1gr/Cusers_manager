CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
SRC = main.c menu.c user.c utils.c math_tools.c

users_manager: $(SRC) menu.h user.h utils.h math_tools.h
	$(CC) $(CFLAGS) $(SRC) -o $@

run: users_manager
	./users_manager

clean:
	rm -f users_manager users_manager.exe

.PHONY: run clean
