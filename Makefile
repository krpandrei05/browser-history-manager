CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I include

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)
BIN = browser-history-manager

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) $^ -o $@

run: $(BIN)
	./$(BIN)

check: $(BIN)
	chmod +x checker.sh
	./checker.sh

clean:
	rm -f $(BIN) src/*.o valgrind_result.txt

.PHONY: all run check clean
