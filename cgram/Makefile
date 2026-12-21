CC=gcc
CFLAGS=-ansi -pedantic -Wall -Wextra -Wfatal-errors -Werror -O0 -g -ggdb
LDFLAGS=-g -ggdb
OBJ=alloc.o error.o gram.o io.o scan.o table.o

.PHONY: scan
scan: $(OBJ)

alloc.o: alloc.c alloc.h table.h error.h
error.o: error.c io.h
gram.o: gram.c error.h tok.h gram.h
io.o: io.c bool.h error.h io.h
scan.o: scan.c bool.h scan.h io.h types.h lims.h table.h
table.o: table.c alloc.h bool.h error.h table.h

.PHONY: test
test:
	make -C tests
	make -C tests clean

.PHONY: clean
clean:
	rm -f $(OBJ)
