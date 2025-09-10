CC = gcc
CFLAGS = -Wall

PROGS = $(wildcard *.c)
OBJS = $(PROGS:.c=.o)

INCLUDEDIR = ../include/


LIBARY = libmyBigchars.a

LIB = -lmyTerm
LIBDIR = -L../myTerm
HEADER = ../include/myTerm.h

all:$(OBJS) $(PROGS) $(LIBARY)

$(LIBARY): $(OBJS)
	ar -rcs $@ $(OBJS) 

$(OUT):$(OBJS)
	$(CC) -g -o $@ $(OBJS) $(LIBDIR) $(LIB)

%.o: $.c $(HEADER)
	$(CC) $(CFLAGS) $< -c -g -o $@ -I../include/ $(LIBDIR) $(LIB)

format:
	find . -type f -name '*.[ch]' | xargs clang-format --style=GNU -i --verbose

clean:
	rm -rf $(OBJS)
	rm -rf $(OUT)
	rm -rf $(LIBARY)