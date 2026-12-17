CC=cc -ansi -pedantic -I../ -g -ggdb
TESTS=grammar

.PHONY: grammar test

test: grammar

grammar: print_grammar test_ansi.sh shared/ansi.y
	@./test_ansi.sh

print_grammar: print_grammar.c ../gram.c ../gram.h ../tok.h ../error.h
	$(CC) -o $@ print_grammar.c ../gram.c

.PHONY: clean

clean:
	rm -f print_grammar
