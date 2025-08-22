CC=cc
CFLAGS=-I include --std=c89 -Wpedantic -Wall
LD=cc
LDFLAGS=
OBJS != find src -type f -iname '*.c' | sed 's/src/build/g;s/.c$$/.o/g'

all: hare-kompiler

hare-kompiler: $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

src/lex_strtok.c: include/lex.h
	bash tools/make_lex_strtok.sh < include/lex.h > $@

build/%.o: src/%.c
	$(CC) $(CFLAGS) -c -o $@ $^

clean:
	rm -f $(OBJS) hare-kompiler

.PHONY: all clean
