CC		= CC
CFLAGS	= -std=c17 -Wall -Wextra -pedantic -g -Iinclude -fsanitize=address,undefined

SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)

libds.a: $(OBJS)
	ar rcs $@ $^

test_%: tests/test_%.c libds.a
	$(CC) $(CFLAGS) $< -L. -lds -o $@

clean:
	rm -f src/*.o libds.a test_*