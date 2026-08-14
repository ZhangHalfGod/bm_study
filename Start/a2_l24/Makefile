CC      = gcc
CFLAGS  = -Wall -Wextra -O0 -g -D_GNU_SOURCE -I. -I../common
LDFLAGS =

BIN     = a2_l24
SRC     = l24.c main.c

.PHONY: all test clean

all: $(BIN)

$(BIN): $(SRC) l24.h ../common/assert_util.h
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

test: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN)
