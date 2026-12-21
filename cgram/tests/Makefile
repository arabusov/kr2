CC=cc -ansi -pedantic -Wall -Wextra -Wfatal-errors -Werror -I../ -g -ggdb
TESTS_EXE=print_grammar call_error

.PHONY: grammar test error

test: error grammar scanner

error: test_error.sh call_error
	@./test_error.sh
grammar: print_grammar test_ansi.sh shared/ansi.y
	@./test_ansi.sh
scanner: test_scan
	@./test_scan

test_scan: test_scan.c ../error.c ../alloc.c ../tok.h ../alloc.h ../error.h ../io.c ../io.h ../scan.c ../scan.h ../table.c ../table.h utils.c utils.h
	$(CC) -DTESTS -o $@ test_scan.c ../error.c ../alloc.c ../io.c ../scan.c ../table.c utils.c

call_error: call_error.c ../error.c ../error.h ../io.c ../io.h
	$(CC) -o $@ call_error.c ../error.c ../io.c

print_grammar: print_grammar.c ../gram.c ../gram.h ../tok.h ../error.h ../alloc.h ../alloc.c ../error.c ../io.c ../io.h utils.c utils.h
	$(CC) -o $@ print_grammar.c ../gram.c ../alloc.c ../error.c ../io.c utils.c

.PHONY: clean

clean:
	rm -f $(TESTS_EXE)
