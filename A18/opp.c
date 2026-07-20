/* 
 * Operator-precedence parser. Follows Section 4.6 from ASU
 *
 * Example 4.27
 * E	: E A E | ( E ) | - E | id
 * A	: + | - | * | / | ^
 *
 * OPP requires no production right side is epsilon or two adjacent
 * nonterminals. Then, the grammar E4.27 is modified:
 *
 * E	: E + E
 *	| E - E
 *	| E * E
 *	| E / E
 *	| E ^ E
 *	| ( E )
 *	| - E
 *	| id
 */

#include <stdio.h>
#include <stdlib.h>

void error(const char *s)
{
	fprintf(stderr, "Error: %s\n", s);
	exit(1);
}

int eof = 0;

enum symb { 
	PLUS = 0,
	MINUS = 1,
	AST = 2,
	SLASH = 3,
	POWER = 4,
	ID = 5,
	LPAR = 6,
	RPAR = 7,
	ESTREAM = 8
};

#define NSYMB (ESTREAM+1)

void scan(enum symb *tok)
{
	int ch;
	ch = getchar();
	switch (ch) {
		case '(': *tok = LPAR;
		case ')': *tok = RPAR;
		case '+': *tok = PLUS;
		case '-': *tok = MINUS;
		case '*': *tok = AST;
		case '/': *tok = SLASH;
		case '^': *tok = POWER;
		case 'i': *tok = ID;
			  break;
		case EOF:
			  eof = 1;
		case '\n':
			  *tok = ESTREAM;
			  break;
		default:
			  error("scan: unknown symbol");
	}
}

#define SSIZE 1024

#define NONTERM (ESTREAM+1)
int stack[SSIZE] = { ESTREAM };
int sp = 0;

void push(enum symb x)
{
	if (sp >= (SSIZE-2))
		error("Stack overflow");
	stack[++sp] = x;
}

enum symb pop()
{
	enum symb tmp;
	if (sp <= 0)
		error("Stack underflow");
	tmp = stack[sp--];
	return tmp;
}

enum symb lookahead;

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

/* precedence table */

enum prec { PLESS = -1, PEQUL = 0, PMORE = 1, PERRR };

enum prec prec_table[NSYMB][NSYMB] = {
/* + */	{ PMORE, PMORE, PLESS, PLESS, PLESS, PLESS, PLESS, PMORE, PMORE },
/* - */	{ PMORE, PMORE, PLESS, PLESS, PLESS, PLESS, PLESS, PMORE, PMORE },
/* * */	{ PMORE, PMORE, PMORE, PMORE, PLESS, PLESS, PLESS, PMORE, PMORE },
/* / */	{ PMORE, PMORE, PMORE, PMORE, PLESS, PLESS, PLESS, PMORE, PMORE },
/* ^ */	{ PMORE, PMORE, PMORE, PMORE, PLESS, PLESS, PLESS, PMORE, PMORE },
/* id */{ PMORE, PMORE, PMORE, PMORE, PMORE, PERRR, PERRR, PMORE, PMORE },
/* ( */	{ PLESS, PLESS, PLESS, PLESS, PLESS, PLESS, PLESS, PEQUL, PERRR },
/* ) */	{ PMORE, PMORE, PMORE, PMORE, PMORE, PERRR, PERRR, PMORE, PMORE },
/* $ */	{ PLESS, PLESS, PLESS, PLESS, PLESS, PLESS, PLESS, PERRR, PERRR }
};
