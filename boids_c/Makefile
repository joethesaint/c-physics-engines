CC=gcc
CFLAGS=-Wall -I/usr/include/SDL2
LDFLAGS=-lSDL2 -lSDL2_ttf -lm

EXE=boid_simulation

SRCS=main.c boid.c
OBJS=$(SRCS:.c=.o)

all: $(EXE)

$(EXE): $(OBJS)
	$(CC) $(OBJS) -o $(EXE) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXE)
