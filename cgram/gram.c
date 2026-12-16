#include <stdarg.h> /* for variadics */
#include <stdlib.h> /* malloc */

size_t allocated;
void *my_malloc(size_t sz)
{
	allocated += sz;
	return(malloc(sz));
}

#include "tok.h"
#include "error.h"

#include <stdio.h>
void error(const char *str)
{
        fprintf(stderr, "Error: ");
	fprintf(stderr, str);
        fprintf(stderr, "\n");
        exit(EXIT_FAILURE);
}

#define FIRST_GRAM_SYMB (LAST_TOK + 1)
/*
 * G: grammar symbol
 * E: expression
 * L: list
 * OP: operator
 * C: constant
 */
enum gram_sym {
	G_PRIMARY_E = FIRST_GRAM_SYMB,
	G_POSTFIX_E,
	G_ARG_E_L,
	G_UNARY_E,
	G_UNARY_OP,
	G_CAST_E,
	G_MUL_E,
	G_ADD_E,
	G_SHIFT_E,
	G_REL_E,
	G_EQ_E,
	G_AND_E,
	G_XOR_E,
	G_OR_E,
	G_LAND_E,
	G_LOR_E,
	G_COND_E,
	G_ASGN_E,
	G_ASGN_OP,
	G_E,
	G_C_E,
	G_DECLARATION,
	G_DECLARATION_SPEC,
	G_INIT_DECLARATOR_L,
	G_INIT_DECLARATOR,
	G_SC_SPEC,
	G_TYPE_SPEC,
	G_STR_OR_UNION_SPEC,
	G_STR_OR_UNION,
	G_STR_DECLARATION_L,
	G_STR_DECLARATION,
	G_SPEC_QUAL_L,
	G_STR_DECLARATOR_L,
	G_STR_DECLARATOR,
	G_ENUM_SPEC,
	G_ENUM_L,
	G_ENUM,
	G_TYPE_QUAL,
	G_DECLARATOR,
	G_DIRECT_DECLARATOR,
	G_PTR,
	G_TYPE_QUAL_L,
	G_PAR_TYPE_L,
	G_PAR_L,
	G_PAR_DECLARATION,
	G_IDENT_L,
	G_TYPE_NAME,
	G_ABSTRACT_DECLARATOR,
	G_DIRECT_ABSTRACT_DECLARATOR,
	G_INITIALIZER,
	G_INITIALIZER_L,
	G_STATEMENT,
	G_LAB_STATEMENT,
	G_COMPOUND_STATEMENT,
	G_DECLARATION_L,
	G_STATEMENT_L,
	G_E_STATEMENT,
	G_SELECTION_STATEMENT,
	G_ITER_STATEMENT,
	G_JMP_STATEMENT,
	G_TRANSL_UNIT,
	G_EXTERNAL_DECLARATION,
	G_FUNC_DEFINITION,

	G_LAST_GRAM
};

#define START_SYMBOL G_TRANLATION_UNIT
#define N_G_SYM (G_LAST_GRAM - FIRST_GRAM_SYMB)

short **rules_table[N_G_SYM];

short *create_rule (int n, va_list args)
{
	short *rule;
	int i = 0;

	rule = my_malloc(sizeof(short)*(n+1));
	if (NULL == rule)
		error("Out of memory");

	while (i < n) {
		rule[i] = va_arg(args, int);
		i++;
	}

	rule[n] = NULL_TOK;
	return rule;
}

void add_rules_for(short g_sym, int n_rules, ...)
{
	va_list args;
	short **rules;
	int n;

	rules = (short **)my_malloc((n_rules+1)*sizeof(short*));
	if (NULL == rules)
		error("Out of memory");

	rules[n_rules] = NULL;

	va_start(args, n_rules);
	while (n_rules--) {
		n = va_arg(args, int);
		create_rule(n, args);
	}
	va_end(args);

	rules_table[g_sym - FIRST_GRAM_SYMB] = rules;
}

void init_rules(void)
{
	add_rules_for(G_PRIMARY_E, 4,
			1, IDENTIFIER,
			1, CONSTANT,
			1, STRING_LITERAL,
			3, LPAR, G_E, RPAR);
	add_rules_for(G_POSTFIX_E, 8,
			1, G_PRIMARY_E,	
			4, G_POSTFIX_E, LSQ, G_E, RSQ,
			3, G_POSTFIX_E, LPAR, RPAR,
			4, G_POSTFIX_E, LPAR, G_ARG_E_L, RPAR,
			3, G_POSTFIX_E, DOT, IDENTIFIER,
			3, G_POSTFIX_E, PTR_OP, IDENTIFIER,
			2, G_POSTFIX_E, INC_OP,
			2, G_POSTFIX_E, DEC_OP);
	add_rules_for(G_ARG_E_L, 2,
			1, G_ASGN_E,
			3, G_ARG_E_L, COMMA, G_ASGN_E);
	add_rules_for(G_UNARY_E, 6,
			1, G_POSTFIX_E,
			2, INC_OP, G_UNARY_E,
			2, DEC_OP, G_UNARY_E,
			2, G_UNARY_OP, G_CAST_E,
			2, SIZEOF, G_UNARY_E,
			4, SIZEOF, LPAR, G_TYPE_NAME, RPAR);
	add_rules_for(G_UNARY_OP, 6,
			1, AMP,
			1, AST,
			1, PLUS,
			1, MINUS,
			1, TILDE,
			1, EM);
	add_rules_for(G_CAST_E, 2,
			1, G_UNARY_E,
			4, LPAR, G_TYPE_NAME, RPAR, G_CAST_E);
	add_rules_for(G_MUL_E, 4,
			1, G_CAST_E,
			3, G_MUL_E, AST, G_CAST_E,
			3, G_MUL_E, SLASH, G_CAST_E,
			3, G_MUL_E, PERCENT, G_CAST_E);
	add_rules_for(G_ADD_E, 3,
			1, G_MUL_E,
			3, G_ADD_E, PLUS, G_MUL_E,
			3, G_ADD_E, MINUS, G_MUL_E);
	add_rules_for(G_SHIFT_E, 3,
			1, G_ADD_E,
			3, G_SHIFT_E, LEFT_OP, G_ADD_E,
			3, G_SHIFT_E, RIGHT_OP, G_ADD_E);
	add_rules_for(G_REL_E, 5,
			1, G_SHIFT_E,
			3, G_REL_E, LESS, G_SHIFT_E,
			3, G_REL_E, MORE, G_SHIFT_E,
			3, G_REL_E, LE_OP, G_SHIFT_E,
			3, G_REL_E, GE_OP, G_SHIFT_E);
	add_rules_for(G_EQ_E, 3,
			1, G_REL_E,
			3, G_EQ_E, EQ_OP, G_REL_E,
			3, G_EQ_E, NE_OP, G_REL_E);
	add_rules_for(G_AND_E, 2,
			1, G_EQ_E,
			3, G_AND_E, AMP, G_EQ_E);
	add_rules_for(G_XOR_E, 2,
			1, G_AND_E,
			3, G_XOR_E, XOR, G_AND_E);
	add_rules_for(G_OR_E, 2,
			1, G_XOR_E,
			3, G_XOR_E, PIPE, G_XOR_E);
	add_rules_for(G_LAND_E, 2,
			1, G_OR_E,
			3, G_LAND_E, AND_OP, G_OR_E);
	add_rules_for(G_LOR_E, 2,
			1, G_LAND_E,
			3, G_LOR_E, OR_OP, G_LAND_E);
	add_rules_for(G_COND_E, 2,
			1, G_LOR_E,
			5, G_LOR_E, QM, G_E, COL, G_COND_E);
	add_rules_for(G_ASGN_E, 2,
			1, G_COND_E,
			3, G_UNARY_E, G_ASGN_OP, G_ASGN_E);
	add_rules_for(G_ASGN_OP, 11,
			1, EQS,
			1, MUL_ASSIGN,
			1, DIV_ASSIGN,
			1, MOD_ASSIGN,
			1, ADD_ASSIGN,
			1, SUB_ASSIGN,
			1, LEFT_ASSIGN,
			1, RIGHT_ASSIGN,
			1, AND_ASSIGN,
			1, XOR_ASSIGN,
			1, OR_ASSIGN);
	add_rules_for(G_E, 2,
			1, G_ASGN_OP,
			3, G_E, COMMA, G_ASGN_E);
	add_rules_for(G_C_E, 1,
			1, G_COND_E);
	add_rules_for(G_DECLARATION, 2,
			2, G_DECLARATION_SPEC, SC,
			3, G_DECLARATION_SPEC, G_INIT_DECLARATOR_L, SC);
	add_rules_for(G_DECLARATION_SPEC, 6,
			1, G_SC_SPEC,
			2, G_SC_SPEC, G_DECLARATION_SPEC,
			1, G_TYPE_SPEC,
			2, G_TYPE_SPEC, G_DECLARATION_SPEC,
			1, G_TYPE_QUAL,
			2, G_TYPE_QUAL, G_DECLARATION_SPEC);
	add_rules_for(G_INIT_DECLARATOR_L, 2,
			1, G_INIT_DECLARATOR,
			3, G_INIT_DECLARATOR_L, COMMA, G_INIT_DECLARATOR);
	add_rules_for(G_INIT_DECLARATOR, 2,
			1, G_DECLARATOR,
			3, G_DECLARATOR, EQS, G_INITIALIZER);
	add_rules_for(G_SC_SPEC, 5,
			1, TYPEDEF,
			1, EXTERN,
			1, STATIC,
			1, AUTO,
			1, REGISTER);
	add_rules_for(G_TYPE_SPEC, 12,
			1, VOID,
			1, CHAR,
			1, SHORT,
			1, INT,
			1, LONG,
			1, FLOAT,
			1, DOUBLE,
			1, SIGNED,
			1, UNSIGNED,
			1, G_STR_OR_UNION_SPEC,
			1, G_ENUM_SPEC,
			1, TYPE_NAME);
	add_rules_for(G_STR_OR_UNION_SPEC, 3,
			5, G_STR_OR_UNION, IDENTIFIER, LBR, G_STR_DECLARATION_L, RBR,
			4, G_STR_OR_UNION, LBR, G_STR_DECLARATION_L, RBR,
			2, G_STR_OR_UNION, IDENTIFIER);
	add_rules_for(G_STR_OR_UNION, 2,
			1, STRUCT,
			1, UNION);
	add_rules_for(G_STR_DECLARATION_L, 2,
			1, G_STR_DECLARATION,
			2, G_STR_DECLARATION_L, G_STR_DECLARATION);
	add_rules_for(G_STR_DECLARATION, 1,
			3, G_SPEC_QUAL_L, G_STR_DECLARATOR_L, SC);
	add_rules_for(G_SPEC_QUAL_L, 4,
			2, G_TYPE_SPEC, G_SPEC_QUAL_L,
			1, G_TYPE_SPEC,
			2, G_TYPE_QUAL, G_SPEC_QUAL_L,
			1, G_TYPE_QUAL);
	add_rules_for(G_STR_DECLARATOR_L, 2,
			1, G_STR_DECLARATOR,
			3, G_STR_DECLARATOR_L, COMMA, G_STR_DECLARATOR);
	add_rules_for(G_STR_DECLARATOR, 3,
			1, G_DECLARATOR,
			2, COL, G_C_E,
			3, G_DECLARATOR, COL, G_C_E);
        add_rules_for(G_ENUM_SPEC, 3,
                        4, ENUM, LBR, G_ENUM_L, RBR,
                        5, ENUM, IDENTIFIER, LBR, G_ENUM_L, RBR,
                        2, ENUM, IDENTIFIER);
	add_rules_for(G_ENUM_L, 2,
			1, G_ENUM,
			3, G_ENUM_L, COMMA, G_ENUM);
	add_rules_for(G_ENUM, 2,
			1, IDENTIFIER,
			3, IDENTIFIER, EQS, G_C_E);
	add_rules_for(G_TYPE_QUAL, 2,
			1, CONST,
			1, VOLATILE);
	add_rules_for(G_DECLARATOR, 2,
			2, G_PTR, G_DIRECT_DECLARATOR,
			1, G_DIRECT_DECLARATOR);
	add_rules_for(G_DIRECT_DECLARATOR, 7,
			1, IDENTIFIER,
			3, LPAR, G_DECLARATOR, RPAR,
			4, G_DIRECT_DECLARATOR, LSQ, G_C_E, RSQ,
			3, G_DIRECT_DECLARATOR, LSQ, RSQ,
			4, G_DIRECT_DECLARATOR, LPAR, G_PAR_TYPE_L, RPAR,
			4, G_DIRECT_DECLARATOR, LPAR, G_IDENT_L, RPAR,
			3, G_DIRECT_DECLARATOR, LPAR, RPAR);

	add_rules_for(G_PTR, 4,
			1, AST,
			2, AST, G_TYPE_QUAL_L,
			2, AST, G_PTR,
			3, AST, G_TYPE_QUAL_L, G_PTR);
	add_rules_for(G_TYPE_QUAL_L, 2,
			1, G_TYPE_QUAL,
			2, G_TYPE_QUAL_L, G_TYPE_QUAL);
	add_rules_for(G_PAR_TYPE_L, 2,
			1, G_PAR_L,
			3, G_PAR_L, COMMA, ELLIPSIS);
	add_rules_for(G_PAR_L, 2,
			1, G_PAR_DECLARATION,
			3, G_PAR_L, COMMA, G_PAR_DECLARATION);
	add_rules_for(G_PAR_DECLARATION, 3,
			2, G_DECLARATION_SPEC, G_DECLARATOR,
			2, G_DECLARATION_SPEC, G_ABSTRACT_DECLARATOR,
			1, G_DECLARATION_SPEC);
	add_rules_for(G_IDENT_L, 2,
			1, IDENTIFIER,
			3, G_IDENT_L, COMMA, IDENTIFIER);
	add_rules_for(G_TYPE_NAME, 2,
			1, G_SPEC_QUAL_L,
			2, G_SPEC_QUAL_L, G_ABSTRACT_DECLARATOR);
        add_rules_for(G_ABSTRACT_DECLARATOR, 3,
                        1, G_PTR,
                        1, G_DIRECT_ABSTRACT_DECLARATOR,
                        2, G_PTR, G_DIRECT_ABSTRACT_DECLARATOR);
        add_rules_for(G_DIRECT_ABSTRACT_DECLARATOR, 9,
                        3, LPAR, G_ABSTRACT_DECLARATOR, RPAR,
                        2, LSQ, RSQ,
                        3, LSQ, G_C_E, RSQ,
                        3, G_DIRECT_ABSTRACT_DECLARATOR, LSQ, RSQ,
                        4, G_DIRECT_ABSTRACT_DECLARATOR, G_C_E, LSQ, RSQ,
                        2, LPAR, RPAR,
                        3, LPAR, G_PAR_TYPE_L, RPAR,
                        3, G_DIRECT_ABSTRACT_DECLARATOR, LPAR, RPAR,
                        4, G_DIRECT_ABSTRACT_DECLARATOR, LPAR, G_PAR_TYPE_L, RPAR);
        add_rules_for(G_INITIALIZER, 3,
                        1, G_ASGN_E,
                        3, LBR, G_INITIALIZER_L, RBR,
                        4, LBR, G_INITIALIZER_L, COMMA, RBR);
        add_rules_for(G_INITIALIZER_L, 2,
                        1, G_INITIALIZER,
                        3, G_INITIALIZER_L, COMMA, G_INITIALIZER);
        add_rules_for(G_STATEMENT, 6,
                        1, G_LAB_STATEMENT,
                        1, G_COMPOUND_STATEMENT,
                        1, G_E_STATEMENT,
                        1, G_SELECTION_STATEMENT,
                        1, G_ITER_STATEMENT,
                        1, G_JMP_STATEMENT);
        add_rules_for(G_LAB_STATEMENT, 3,
                        3, IDENTIFIER, COL, G_STATEMENT,
                        4, CASE, G_C_E, COL, G_STATEMENT,
                        3, DEFAULT, COL, G_STATEMENT);
        add_rules_for(G_COMPOUND_STATEMENT, 4,
                        2, LBR, RBR,
                        3, LBR, G_STATEMENT_L, RBR,
                        3, LBR, G_DECLARATION_L, RBR,
                        4, LBR, G_DECLARATION_L, G_STATEMENT_L, RBR);
        add_rules_for(G_DECLARATION_L, 2,
                        1, G_DECLARATION,
                        2, G_DECLARATION_L, G_DECLARATION);
        add_rules_for(G_STATEMENT_L, 2,
                        1, G_STATEMENT,
                        2, G_STATEMENT_L, G_STATEMENT);
        add_rules_for(G_E_STATEMENT, 2,
                        1, SC,
                        2, G_E, SC);
        add_rules_for(G_SELECTION_STATEMENT, 3,
                        5, IF, LPAR, G_E, RPAR, G_STATEMENT,
                        7, IF, LPAR, G_E, RPAR, G_STATEMENT, ELSE, G_STATEMENT,
                        5, SWITCH, LPAR, G_E, RPAR, G_STATEMENT);
        add_rules_for(G_ITER_STATEMENT, 4,
                        5, WHILE, LPAR, G_E, RPAR, G_STATEMENT,
                        7, DO, G_STATEMENT, WHILE, LPAR, G_E, RPAR, SC,
                        6, FOR, LPAR, G_E_STATEMENT, G_E_STATEMENT, RPAR, G_STATEMENT,
                        7, FOR, LPAR, G_E_STATEMENT, G_E_STATEMENT, G_E, RPAR, G_STATEMENT);
        add_rules_for(G_JMP_STATEMENT, 5,
                        3, GOTO, IDENTIFIER, SC,
                        2, CONTINUE, SC,
                        2, BREAK, SC,
                        2, RETURN, SC,
                        3, RETURN, G_E, SC);
        add_rules_for(G_TRANSL_UNIT, 2,
                        1, G_EXTERNAL_DECLARATION,
                        2, G_TRANSL_UNIT, G_EXTERNAL_DECLARATION);
        add_rules_for(G_EXTERNAL_DECLARATION, 2,
                        1, G_FUNC_DEFINITION,
                        1, G_DECLARATION);
        add_rules_for(G_FUNC_DEFINITION, 1,
                        4, G_DECLARATION_SPEC, G_DECLARATOR, G_DECLARATION_L, G_COMPOUND_STATEMENT);
}

void test_table(void)
{
        int i;
        for (i = 0; i < N_G_SYM; i++) {
                int j = 0;
                short **rules = rules_table[i];
                printf("rule %d\t: ", i);
                if (NULL == rules) {
                        fprintf(stderr, "rule %d is undefined\n", i);
                        error("Abort.");
                }
                while (NULL != rules[j]) {
                        int k = 0;
                        while (NULL_TOK != rules[j][k]) {
                                if (rules[j][k] < 0) {
                                        fprintf(stderr, "negative sym %d in rule %d for g_sym %d\n",
                                                        k, j, i);
                                        error("Abort.");
                                }
                                printf("%d ", rules[j][k]);
                                k++;
                        }
                        printf("\n\t| ");
                        j++;
                }
        }
}

int main(void)
{
	init_rules();
	printf("Total allocated: %zu\n", allocated);
        printf("# syms = %d\n", N_G_SYM);
        test_table();
	return 0;
}
