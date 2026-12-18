CC=clang -ansi -pedantic -Wall -Wextra -Wfatal-errors -I../ -g -ggdb
TESTS_EXE=print_grammar call_error

.PHONY: grammar test error

test: error grammar

error: test_error.sh call_error
	@./test_error.sh
grammar: print_grammar test_ansi.sh shared/ansi.y
	@./test_ansi.sh

call_error: call_error.c ../gram.c ../error.h
	$(CC) -o $@ call_error.c ../gram.c

print_grammar: print_grammar.c ../gram.c ../gram.h ../tok.h ../error.h
	$(CC) -o $@ print_grammar.c ../gram.c

.PHONY: clean

clean:
	rm -f $(TESTS_EXE)
