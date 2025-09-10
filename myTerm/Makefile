CC = gcc
CFLAGS = -Wall

PROGS = $(wildcard *.c)
OBJS = $(PROGS:.c=.o)

OUT = ../console/pr03

LIBARY = libmyTerm.a
all: $(OBJS) $(PROGS) $(LIBARY)

$(LIBARY): $(OBJS)
	ar -rcs $@ $(OBJS) 

# $(OUT): $(OBJS)
# 	$(CC) $(CFLAGS) -o $@ $^

%.o : %.c
	$(CC) $(CFLAGS) -c -g -o $@ $<

format:
	find . -type f -name '*.[ch]' | xargs clang-format --style=GNU -i --verbose

run:
	./$(OUT)
clean:
	rm -rf $(OBJS)
	rm -rf $(OUT)
	rm -rf $(LIBARY)