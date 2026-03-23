###############################################
# Makefile for latinsolver
# make         - build the executable
# make clean   - remove object files and the executable
###############################################

PROJ   = latinsolver
CC     = gcc
CFLAGS = -std=c99 -Wall -Wuninitialized -Wunreachable-code -pedantic -g
LFLAGS = -lm

C_FILES := $(wildcard *.c)
OBJS    := $(patsubst %.c,%.o,$(C_FILES))

$(PROJ): $(OBJS)
	$(CC) -o $(PROJ) $(OBJS) $(LFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o $(PROJ)
