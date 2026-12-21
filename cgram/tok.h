#ifndef TOK_H
#define TOK_H

#include "types.h"
#define IDENT_LEN 31

enum tok {
	NULL_TOK = 0,

	IDENT_TOK, CONST_TOK, STRLIT_TOK, SIZEOF,

	PTR_OP, INC_OP, DEC_OP, LEFT_OP, RIGHT_OP, LE_OP, GE_OP, EQ_OP, NE_OP,
	AND_OP, OR_OP,

	MUL_ASSIGN, DIV_ASSIGN, MOD_ASSIGN, ADD_ASSIGN,
	SUB_ASSIGN, LEFT_ASSIGN, RIGHT_ASSIGN, AND_ASSIGN,
	XOR_ASSIGN, OR_ASSIGN, TYPE_NAME,

	TYPEDEF, EXTERN, STATIC, AUTO, REGISTER,
	CHAR, SHORT, INT, LONG, SIGNED, UNSIGNED, FLOAT, DOUBLE,
	CONST, VOLATILE, VOID,
	STRUCT, UNION, ENUM,
	CASE, DEFAULT, IF, ELSE, SWITCH, WHILE, DO, FOR,
	GOTO, CONTINUE, BREAK, RETURN,

	ELLIPSIS,
	LPAR, RPAR,
	LSQ, RSQ,
	LBR, RBR,
	DOT, COMMA, SC,

	AMP, AST, PLUS, MINUS, TILDE, EM, QM, COL, EQS,
	SLASH, PERCENT, LESS, MORE, XOR, PIPE,

	EOF_TOK,

	LAST_TOK /* unused, only for internals */
};

union iconst_val
{
	tchar c;
	tint i;
	tuint u;
	tlong l;
	tulong ul;
};

enum iconst_type { NOT_CONST=0, CH_CONST, UCH_CONST,
	INT_CONST, UINT_CONST, LONG_CONST, ULONG_CONST };

struct iconst
{
	enum iconst_type type;
	union iconst_val val;
};

enum fconst_type { SINGLE_CONST, DOUBLE_CONST };

union fconst_val
{
	float f;
	double d;
};

struct fconst
{
	enum fconst_type type;
	union fconst_val val;
};

union tok_val
{
	char *ident;
	struct iconst iconst;
	struct fconst fconst;
	char *strlit;
	char *typename;
};

struct token
{
	enum tok type;
	union tok_val val;
};

#endif /* TOK_H */
