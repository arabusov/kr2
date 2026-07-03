/*
 * A18.1, lvalue
 * Grammar:
 * EL	: e
 *	| e , EL
 *	;
 * ELo	: EL
 *	| ""
 *	;
 * P	: i
 *	| c
 *	| s
 *	| ( e )
 *	| P ( ELo )
 *	| P [ e ]
 *	| L . i
 *	| P - i
 *	;
 * L	: i
 *	| P [ e ]
 *	| L . i
 *	| P - i
 *	| * e
 *	| ( L )
 *
 *
 * The grammar contains left recursion.
 *
 * 1) We eliminate immediate left recursion in L:
 *
 * lvalue
 * L	: i RL | P [ e ] RL | P - i RL | * e RL | ( L ) RL
 * RL	: . i RL | ""
 *
 * 2) Then, we replace the only production of P -> L . i RP wiht the current L
 * production:
 *
 * P	: i
 *	| c
 *	| s
 *	| ( e )
 *	| i RL . i
 *	| ( L ) RL . i
 *	| * e RL . i
 *	| P ( ELo )
 *	| P [ e ]
 *	| P [ e ] RL . i
 *	| P - i RL . i
 *	| P - i
 *	;
 *
 * 3) We eliminate immediate left recursion in P:
 * P	: i RP
 *	| c RP
 *	| s RP
 *	| ( e ) RP
 *	| i RL . i RP
 *	| ( L ) RL . i RP
 *	| * e RL . i RP
 *	;
 * RP	: ( ELo ) RP
 *	| [ e ] RP
 *	| [ e ] RL . i RP
 *	| - i RL . i RP
 *	| - i RP
 *	| ""
 *	;
 * 
 * Now we need to left-factor the grammar:
 *
 * L    : i RL
 *      | * e RL
 *      | P LF
 *      | ( L ) RL
 *      ;
 * LF   : [ e ] RL
 *      | - i RL
 *      ;
 * RP   : ( ELo ) RP
 *      | [ e ] RPF
 *      | - i RPF
 *      | ""
 *      ;
 * RPF  : RP
 *      | RL . i RP
 *      ;
 * P    : i RPF
 *      | c RP
 *      | s RP
 *      | ( PF
 *      | * e RL . i RP
 *      | [ e ] RPF
 *      | - i RP
 *      ;
 * PF   : e ) RP
 *      | ELo ) RP
 *      | L ) RL . RP
 *      ;
 *
 */

#include <stdio.h>
#include <stdlib.h>

void error(const char *s)
{
	fprintf(stderr, "Error: %s\n", s);
	exit(1);
}

void print_node(const char *s, int offset)
{
	while (offset--)
		putchar(' ');
	puts(s);
}

void scan(int *tok)
{
	*tok = getchar();
	switch (*tok) {
		case '(':
		case ')':
		case '[':
		case ']':
		case '-':
		case '*':
		case '.':
		case 'i':
		case 'c':
		case 's':
		case 'e':
		case EOF:
		case '\n':
			break;
		default:
			fprintf(stderr, "%d: ", *tok);
			error("unknown token");
	}
}

#define BLEN 1024
int buffer[BLEN];
int sp = -1;
int bp = -1;

void print_buffer()
{
        int i;
        printf("bp = %d, sp = %d\n", bp, sp);
        for (i = 0; i < sp + 1; i ++) {
                if (sp != i)
                        printf("    ");
                else
                        printf("--->");
                printf("%d(%c)\n", buffer[i], (char)buffer[i]);
        }
}

int lookahead = EOF;

void next()
{
	if (sp >= (BLEN-1))
		error("Input buffer overflown");
	if (sp < bp) {
		lookahead = buffer[++sp];
		return;
	}
	scan(&buffer[++sp]);
	bp = sp;
	lookahead = buffer[sp];
}

void pop()
{
	if (sp <= 0)
		error("Input buffer is empty");
	sp--;
	lookahead = buffer[sp];
}

void reset_input()
{
	if (sp < 0)
		error("Input is empty");
	sp = 0;
	bp = 0;
	buffer[sp] = lookahead;
}

void rw_stack(int old_sp)
{
        sp = old_sp;
        lookahead = buffer[sp];
}

/* EL	: e
 *	| e , EL */
int ELo()
{
	if ('e' == lookahead) {
		next();
		if (',' == lookahead) {
			next();
			if (ELo()) {
				print_node("ELo	-> e , ELo", sp);
				return 1;
			}
			pop();
			/* fall through, because reasons */
			/* buffer points to ',' */
		}
		print_node("ELo -> e", sp);
		/* buffer may or may not point to ',', but 'e' is matched  */
		return 1;
	}
	/* match epsilon */
	return 1;
}

/*
 * primary
 */
int RP();
int dotiRP()
{
	if ('.' == lookahead) {
		next();
		if ('i' == lookahead) {
			next();
			if (RP()) {
				print_node(" e", sp);
				return 1;
			}
			pop();
		}
		pop();
	}
	return 0;
}

/* RP	
 */
 
int RL();	/* forward declaration */
int L();	/* forward declaration */
int RPF();      /* forward declaration */

/* RP   : ( ELo ) RP
 *      | [ e ] RPF
 *      | - i RPF
 *      | ""
 *      ;
 */
int RP()
{
	int old_sp = -1;
        /* RP : ( ELo ) RP */
        old_sp = sp;
	if ('(' == lookahead) {
		next();
		if (ELo()) {
			if (')' == lookahead) {
                                if (RP()) {
                                        print_node("RP -> ( ELo ) RP", sp);
                                        return 1;
                                }
                        }
		}
        }
        rw_stack(old_sp);
	/* RP : [ e ] RPF */
	if ('[' == lookahead) {
		next();
		if ('e' == lookahead) {
			next();
			if (']' == lookahead) {
				next();
				if (RPF()) {
                                        print_node("RP -> [ e ] RPF", sp);
					return 1;
                                }
                                pop();
                        }
                        pop();
                }
                pop();
	}
	/* RP   : - i RPF */
	if ('-' == lookahead) {
		next();
		if ('i' == lookahead) {
			next();
                        if (RPF()) {
                                print_node("RP -> - i RPF", sp);
                                return 1;
                        }
                        pop();
		}
		pop();
	}
	/* RP   : "" */
        /* this matches epsilon: */
	return 1;
}

/* RPF  : RP
 *      | RL . i RP
 *      ;
 */
int RPF()
{
        int old_sp;
        if (RP()) {
                print_node("RPF -> RP", sp);
                return 1;
        }
        old_sp = sp;
        if (RL()) {
                if ('.' == lookahead) {
                        next();
                        if ('i' == lookahead) {
                                next();
                                if (RP()) {
                                        print_node("RPF -> RL . i RP", sp);
                                        return 1;
                                }
                        }
                }
        }
        rw_stack(old_sp);
        return 0;
}

/* PF   : e ) RP
 *      | ELo ) RP
 *      | L ) RL . RP
 *      ;
 */
int PF()
{
        int old_sp;
        old_sp = sp;
        if ('e' == lookahead) {
                next();
                if (')' == lookahead) {
                        next();
                        if (RP()) {
                                print_node("PF -> e ) RP", sp);
                                return 1;
                        }
                        pop();
                }
                pop();
        }
        if (ELo()) {
                if (')' == lookahead) {
                        next();
                        if (RP()) {
                                print_node("PF -> ELo ) RP", sp);
                                return 1;
                        }
                }
        }
        rw_stack(old_sp);
        if (L()) {
                if (')' == lookahead) {
                        next();
                        if (RL()) {
                                if ('.' == lookahead) {
                                        next();
                                        if (RP()) {
                                                print_node("PF -> L ) RL . RP", sp);
                                                return 1;
                                        }
                                }
                        }
                }
        }
        rw_stack(old_sp);
        return 0;
}
 
/* helper function to shorten P() */
int RLdotiRP()
{
	int old_sp = sp;
	if (RL())
		if (dotiRP())
			return 1;
	rw_stack(old_sp);
	return 0;
}

/*
 * P    : i RPF
 *      | c RP
 *      | s RP
 *      | ( PF
 *      | * e RL . i RP
 *      | [ e ] RPF
 *      | - i RP
 *      ;
 */

int P()
{
	int old_sp;
	old_sp = sp;
        /* P    : i RPF */
        if ('i' == lookahead) {
                next();
                if (RPF()) {
			print_node("P -> i RPF", sp);
			return 1;
		}
                pop();
	}
        /* P    : c RP */
        /* P    : s RP */
        if ('c' == lookahead || 's' == lookahead) {
                next();
                if (RP()) {
                        print_node("P -> c/s RP", sp);
                        return 1;
                }
                pop();
        }
         /* P   : ( PF */
	if ('(' == lookahead) {
                next();
                if (PF()) {
                        printf("P -> ( PF", sp);
                        return 1;
                }
                pop();
	}
        /* P    : * e RL . i RP */
	if ('*' == lookahead) {
		next();
		if ('e' == lookahead) {
			next();
			if (RLdotiRP()) {
				print_node("P -> * e RL . RP", sp);
				return 1;
			}
                        pop();
		}
                pop();
	}
        /* P   : [ e ] RPF */
        if ('[' == lookahead) {
                next();
                if ('e' == lookahead) {
                        next();
                        if (']' == lookahead) {
                                next();
                                if (RPF()) {
                                        print_node("P -> [ e ] RPF", sp);
                                        return 1;
                                }
                                pop();
                        }
                        pop();
                }
                pop();
        }
        /* P   : - i RP */
        if ('-' == lookahead) {
                next();
                if ('i' == lookahead) {
                        next();
                        if (RP()) {
                                print_node("P -> - i RP", sp);
                                return 1;
                        }
                        pop();
                }
                pop();
        }
	return 0;
}

/* lvalue */

/*
 * RL	: . i RL
 *      | ""
 */
int RL()
{
	if (lookahead == '.') {
		next();
		if (lookahead == 'i') {
			next();
			if (RL()) {
				print_node("RL-> . i RL", sp);
				return 1;
			}
			pop();
		}
		pop();
	}
	return 1;	/* eat up an empty string */
}

/*
 * LF   : [ e ] RL
 *      | - i RL
 */
int LF()
{
        /* L   : [ e ] RL*/
        if ('[' == lookahead) {
                next();
                if ('e' == lookahead) {
                        next();
                        if (']' == lookahead) {
                                next();
                                if (RL()) {
                                        print_node("LF -> [ e ] RL", sp);
                                        return 1;
                                }
                                pop();
                        }
                        pop();
                }
                pop();
        }
        /* L    : - i RL */
        if ('-' == lookahead) {
                next();
                if ('i' == lookahead) {
                        next();
                        if (RL()) {
                                print_node("LF -> -i RL", sp);
                                return 1;
                        }
                        pop();
                }
                pop();
        }
        return 0;
}

/* L    : i RL
 *      | * e RL
 *      | P LF
 *      | ( L ) RL
 *      ;
*/
int L()
{
	int old_sp;
	old_sp = sp;
	/* L -> i RL */
	if ('i' == lookahead) {
		next();
		if (RL()) {
			print_node("L -> i RL", sp);
			return 1;
		}
		pop();
        }
	/* * e RL */
	if ('*' == lookahead) {
		next();
		if ('e' == lookahead) {
			next();
			if (RL()) {
				print_node("L -> * e RL\n", sp);
				return 1;
			}
                        pop();
		}
		pop();
	}
        /* P    : P LF */
        if (P()) {
                if (LF()) {
                        print_node("L -> P LF", sp);
                        return 1;
                }
        }
        rw_stack(old_sp);
	/* ( L ) RL */
	if ('(' == lookahead) {
		next();
		old_sp = sp;
		if (L()) {
			if (')' == lookahead) {
				next();
				if (RL()) {
					print_node("L -> ( L ) RL", sp);
					return 1;
				}
				pop();
			}
		}
	}
	rw_stack(old_sp);
	return 0;
}

void match(int tok)
{
	if (tok == lookahead) {
		next();
		return;
	}
        print_buffer();
	error("could not match token");
}

void match_lvalue()
{
        int old_sp = sp;
	if (L()) {
		if ('\n' == lookahead) {
			next();
			return;
		}
	}
        rw_stack(old_sp);
	printf("token: %d\n", lookahead);
        print_buffer();
	error("could not match token");
}

void parse()
{
	next(); /* initialize lookahead and buffer */

	while (EOF != lookahead) {
		match_lvalue();
		reset_input();
	}
}

int main()
{
	parse();
	return 0;
}
