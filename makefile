# EECS 348 - Lab 8 Makefile (simple, independent targets)

CC = gcc
CFLAGS = -std=c17

# Build each program independently
nfl: nfl_score.c
	$(CC) $(CFLAGS) -o nfl nfl_score.c

temp: temp_convert.c
	$(CC) $(CFLAGS) -o temp temp_convert.c

clean:
	rm -f nfl temp