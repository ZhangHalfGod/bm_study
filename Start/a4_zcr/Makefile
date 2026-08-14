CC      = gcc
CFLAGS  = -Wall -Wextra -O0 -g -D_GNU_SOURCE -I. -I../common -I../a1_synth
LDFLAGS = -lm

BIN     = a4_zcr
SRC     = zcr.c main.c ../a1_synth/synth.c

.PHONY: all test clean

all: $(BIN)

$(BIN): $(SRC) zcr.h ../a1_synth/synth.h ../common/assert_util.h
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

test: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN)
