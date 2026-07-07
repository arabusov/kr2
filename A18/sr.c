/*
 * Shift-reduce parser. Follows Section 4.5 from ASU, The Dragon Book
 *
 * Grammar: Example 4.22
 * E	: E + E
 *	| E * E
 *	| ( E )
 *	| id
 *	;
 *
 * I assume start symbol is E.
 */
#include <stdio.h>
#include <stdlib.h>

void error(const char *s)
{
	fprintf(stderr, "Error: %s\n", s);
	exit(1);
}

int eof = 0;

void scan(int *tok)
{
	*tok = getchar();
	switch (*tok) {
		case '(':
		case ')':
		case '*':
		case '+':
		case 'i': /* means id, a terminal symbol */
			break;
		case EOF:
			eof = 1;
		case '\n':
			*tok = '$';
			break;
		default:
			fprintf(stderr, "%d: ", *tok);
			error("unknown token");
	}
}

#define SSIZE 1024

int stack[SSIZE] = { '$' };
int sp = 0;

void push(int x)
{
	if (sp >= (SSIZE-2))
		error("Stack overflow");
	stack[++sp] = x;
}

int pop()
{
	int tmp;
	if (sp <= 0)
		error("Stack underflow");
	tmp = stack[sp--];
	return tmp;
}

int lookahead;

void next()
{
	scan(&lookahead);
}

void shift()
{
	push(lookahead);
	next();
}

void reduce(int nred, int symb)
{
	while (nred--)
		pop();
	push(symb);
}

int is_h4()
{
	int top = stack[sp];
	return ('i' == top);
}

int is_h1()
{
	if (sp < 2)
		return 0;
	return (('E' == stack[sp]) &&
		('+' == stack[sp-1]) &&
		('E' == stack[sp-2]));
}

int is_h2()
{
	if (sp < 2)
		return 0;
	return (('E' == stack[sp]) &&
		('*' == stack[sp-1]) &&
		('E' == stack[sp-2]));
}

int is_h3()
{
	if (sp < 2)
		return 0;
	return ((')' == stack[sp]) &&
		('E' == stack[sp-1]) &&
		('(' == stack[sp-2]));
}

int is_accept()
{
	return (('$' == lookahead) &&
			(1 == sp) &&
			('E' == stack[1]));
}

void parse()
{
	while (1) {
		if (is_h1()) {
			printf("E -> E + E\n");
			reduce(3, 'E');
			continue;
		}
		if (is_h2()) {
			printf("E -> E * E\n");
			reduce(3, 'E');
			continue;
		}
		if (is_h3()) {
			printf("E -> ( E )\n");
			reduce(3, 'E');
			continue;
		}
		if (is_h4()) {
			printf("E -> id\n");
			reduce(1, 'E');
			continue;
		}
		if (is_accept())
			break;
		if ('$' != lookahead)
			shift();
		else if (!eof)
			continue;
		else
			error("Unexpected EOF");
	}
}

int main()
{
	do {
		sp = 0;
		stack[sp] = '$';
		next();
		if (eof)
			break;
		parse();
	} while (1);
	return 0;
}
