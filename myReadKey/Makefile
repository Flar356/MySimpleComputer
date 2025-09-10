CC = gcc
CFLAGS = -Wall

PROGS = $(wildcard *.c)
OBJS = $(PROGS:.c=.o)

INCLUDEDIR = ../include/
OUT = pr05

LIBARY = libmyReadKey.a

LIB = -lmyTerm
LIBDIR = -L../myTerm
HEADER = ../include/myTerm.h

LIB1 = -lmySimpleComputer
LIBDIR1 = -L../mySimpleComputer
HEADER1 = ../include/mySimpleComputer.h

all: $(OBJS) $(PROGS) $(LIBARY)

$(LIBARY): $(OBJS)
	ar -rcs $@ $(OBJS) 

# $(OUT): $(OBJS)
# 	$(CC) $(CFLAGS) -o $@ $^

%.o : %.c $(HEADER) $(HEADER1)
	$(CC) $(CFLAGS) $< -c -g -o $@  -I../include/ $(LIBDIR) $(LIB) $(LIBDIR1) $(LIB1)

format:
	find . -type f -name '*.[ch]' | xargs clang-format --style=GNU -i --verbose

run:
	./$(OUT)
clean:
	rm -rf $(OBJS)
	rm -rf $(OUT)
	rm -rf $(LIBARY)