CC = gcc
CFLAGS = -Wall -Wextra -pedantic -g -O0
PROGRAMS = stack recursion heap aliasing leak invalid_read invalid_write uninitialized crash

all: $(PROGRAMS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)

.PHONY: all clean
