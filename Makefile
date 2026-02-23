CC      = gcc
CFLAGS  = -Wall -Wextra -O2

ALL     = l2c c2c l2l

all: $(ALL)

l2c: l2c.c relay.c relay.h
	$(CC) $(CFLAGS) -o $@ l2c.c relay.c

c2c: c2c.c relay.c relay.h
	$(CC) $(CFLAGS) -o $@ c2c.c relay.c

l2l: l2l.c relay.c relay.h
	$(CC) $(CFLAGS) -o $@ l2l.c relay.c

clean:
	rm -f $(ALL)

.PHONY: all clean
