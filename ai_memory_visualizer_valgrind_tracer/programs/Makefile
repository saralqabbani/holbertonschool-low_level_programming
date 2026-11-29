CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -g -O0
PROGRAMS = stack recursion heap aliasing

all: $(PROGRAMS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMS)

.PHONY: all clean
