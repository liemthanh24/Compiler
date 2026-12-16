CFLAGS = -c -Wall
CC = gcc

OBJS = main.o parser.o scanner.o reader.o charcode.o token.o error.o symtab.o semantics.o debug.o codegen.o

all: kplc

kplc: ${OBJS}
	${CC} ${OBJS} -o kplc

.PHONY: all test clean

%.o: %.c
	${CC} ${CFLAGS} $<

# Compile every tests/*.kpl to RISC-V assembly (.s)
test: kplc
	@for f in tests/*.kpl; do \
	  name=`basename $$f .kpl`; \
	  rm -f tests/$$name.s; \
	  ./kplc $$f tests/$$name.s && echo "$$name: OK" || echo "$$name: FAILED"; \
	done

clean:
	rm -f *.o *~ kplc kplc.exe tests/*.s
