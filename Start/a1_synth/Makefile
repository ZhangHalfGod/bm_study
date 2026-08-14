CC      = gcc
CFLAGS  = -Wall -Wextra -O0 -g -D_GNU_SOURCE -I. -I../common
LDFLAGS = -lm

BIN     = a1_synth
SRC     = synth.c main.c ../common/wav_util.c

.PHONY: all test plot clean

all: $(BIN)

$(BIN): $(SRC) synth.h ../common/wav_util.h ../common/assert_util.h
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

test: $(BIN)
	./$(BIN)

plot: test
	python3 plot.py stereo.txt

clean:
	rm -f $(BIN) ch1.bin stereo.txt stereo.wav stereo.png
