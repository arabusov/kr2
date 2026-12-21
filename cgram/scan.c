#include <assert.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include "alloc.h"
#include "bool.h"
#include "io.h"
#include "types.h"
#include "lims.h"
#include "table.h"
#include "scan.h"
#include "error.h"

#ifdef TESTS /* set to extern if run unit tests */
#define STRG_C extern
#else
#define STRG_C static
#endif	/* TESTS */

#ifndef isblank /* ISO C99 defines isblank */
static int isblank(int c)
{
	return (' ' == c) || ('\t' == c);
}
#endif /* isblank */

static bool is_c_letter(int c)
{
	return isalpha(c) || ('_' == c);
}

static enum tok keyw(char *s, size_t sz, const char *cmp, const size_t ksz,
		 const enum tok kw)
{
	if (sz == ksz) {
		if (memcmp(s, cmp, sz))
			return NULL_TOK;
		return kw;
	}
	return NULL_TOK;
}

#define DM(x) (x), (sizeof(x)-1)

STRG_C enum tok scan_keyw(char *s, size_t sz)
{
	if (sz <= 1)
		return NULL_TOK;
	switch (s[0]) {
	case 'a':
		return keyw(s, sz, DM("auto"), AUTO);
	case 'b':
		return keyw(s, sz, DM("break"), BREAK);
	case 'c':
		switch (s[1]) {
		case 'a':
			return keyw(s, sz, DM("case"), CASE);
		case 'h':
			return keyw(s, sz, DM("char"), CHAR);
		case 'o':
			if (sz <= 3)
				return NULL_TOK;
			if (s[2] != 'n')
				return NULL_TOK;
			switch (s[3]) {
			case 's':
				return keyw(s, sz, DM("const"), CONST);
			case 't':
				return keyw(s, sz, DM("continue"), CONTINUE);
			default:
				return NULL_TOK;
			}
		default:
			return NULL_TOK;
		}
	case 'd':
		switch (s[1]) {
		case 'e':
			return keyw(s, sz, DM("default"), DEFAULT);
		case 'o':
			switch (s[2]) {
			case '\0':
				return DO;
			case 'u':
				return keyw(s, sz, DM("double"), DOUBLE);
			default:
				return NULL_TOK;
			}
		default:
			return NULL_TOK;
		}
	case 'e':
		switch (s[1]) {
		case 'l':
			return keyw(s, sz, DM("else"), ELSE);
		case 'n':
			return keyw(s, sz, DM("enum"), ENUM);
		case 'x':
			return keyw(s, sz, DM("extern"), EXTERN);
		default:
			return NULL_TOK;
		}
	case 'f':
		switch (s[1]) {
		case 'l':
			return keyw(s, sz, DM("float"), FLOAT);
		case 'o':
			return keyw(s, sz, DM("for"), FOR);
		default:
			return NULL_TOK;
		}
	case 'g':
		return keyw(s, sz, DM("goto"), GOTO);
	case 'i':
		switch (s[1]) {
		case 'f':
			return keyw(s, sz, DM("if"), IF);
		case 'n':
			return keyw(s, sz, DM("int"), INT);
		default:
			return NULL_TOK;
		}
	case 'l':
		return keyw(s, sz, DM("long"), LONG);
	case 'r':
		if (sz <= 3)
			return NULL_TOK;
		switch (s[2]) {
		case 'g':
			return keyw(s, sz, DM("register"), REGISTER);
		case 't':
			return keyw(s, sz, DM("return"), RETURN);
		default:
			return NULL_TOK;
		}
	case 's':
		switch (s[1]) {
		case 'h':
			return keyw(s, sz, DM("short"), SHORT);
		case 'i':
			if (sz <= 3)
				return NULL_TOK;
			switch (s[2]) {
			case 'g':
				return keyw(s, sz, DM("signed"), SIGNED);
			case 'z':
				return keyw(s, sz, DM("sizeof"), SIZEOF);
			default:
				return NULL_TOK;
			}
		case 't':
			if (sz <= 3)
				return NULL_TOK;
			switch (s[2]) {
			case 'a':
				return keyw(s, sz, DM("static"), STATIC);
			case 'r':
				return keyw(s, sz, DM("struct"), STRUCT);
			default:
				return NULL_TOK;
			}
		case 'w':
			return keyw(s, sz, DM("switch"), SWITCH);
		default:
			return NULL_TOK;
		}
	case 't':
		return keyw(s, sz, DM("typedef"), TYPEDEF);
	case 'u':
		if (sz <= 3)
			return NULL_TOK;
		switch (s[2]) {
		case 'i':
			return keyw(s, sz, DM("union"), UNION);
		case 's':
			return keyw(s, sz, DM("unsigned"), UNSIGNED);
		default:
			return NULL_TOK;
		}
	case 'v':
		if (sz <= 3)
			return NULL_TOK;
		switch (s[2]) {
		case 'i':
			return keyw(s, sz, DM("void"), VOID);
		case 'l':
			return keyw(s, sz, DM("volatile"), VOLATILE);
		default:
			return NULL_TOK;
		}
	case 'w':
		return keyw(s, sz, DM("while"), WHILE);
	default:
		return NULL_TOK;
	}
	return NULL_TOK;
}

enum base { NOINT = 0, DEC, OCT, HEX };
enum suff { NOSUF, USUF, LSUF, ULSUF };

static void set_itype_nosuf(tulong val, enum base bs, struct iconst *cn)
{
	if (val <= TINT_MAX) {
		cn->type = INT_CONST;
		cn->val.i = (tint) val;
		return;
	}
	if ((bs == OCT) || (bs == HEX)) {
		if (val <= TUINT_MAX) {
			cn->type = UINT_CONST;
			cn->val.u = (tuint) val;
			return;
		}
	}
	if (val <= TLONG_MAX) {
		cn->type = LONG_CONST;
		cn->val.l = (tlong) val;
		return;
	}
	cn->type = ULONG_CONST;
	cn->val.ul = val;
}

static void set_itype_suf(tulong val, enum suff sf, struct iconst *cn)
{
	assert((sf == USUF) || (sf == LSUF));
	if ((sf == USUF) && (val <= TUINT_MAX)) {
		cn->type = UINT_CONST;
		cn->val.u = (tuint) val;
		return;
	}
	if ((sf == LSUF) && (val <= TLONG_MAX)) {
		cn->type = LONG_CONST;
		cn->val.l = (tlong) val;
		return;
	}
	cn->type = ULONG_CONST;
	cn->val.ul = val;
}

static void set_itype(tulong val, enum base bs, enum suff sf, struct iconst *cn)
{
	switch (sf) {
	case NOSUF:
		set_itype_nosuf(val, bs, cn);
		break;
	case USUF:
	case LSUF:
		set_itype_suf(val, sf, cn);
		break;
	case ULSUF:
		cn->type = ULONG_CONST;
		cn->val.ul = val;
	}
}

#define UC(ch) (ch+('A'-'a'))
#define LC(ch) (ch+('a'-'A'))
#define ISA(x,lc) ((src[sz-x] == lc) || (src[sz-x] == UC(lc)))
static enum suff det_suff(char *src, size_t sz)
{
	if (sz < 2)
		return NOSUF;
	if (sz > 2)
		if ((ISA(2, 'l') && ISA(1, 'u'))
		    || (ISA(2, 'u') && ISA(1, 'l')))
			return ULSUF;
	assert(sz >= 2);
	if (ISA(1, 'l'))
		return LSUF;
	if (ISA(1, 'u'))
		return USUF;
	return NOSUF;
}

static size_t trunk_size(size_t sz, enum suff sf)
{
	switch (sf) {
	case ULSUF:
		sz -= 2;
		break;
	case USUF:
	case LSUF:
		sz--;
		break;
	case NOSUF:
		break;
	}
	return sz;
}

#define TULONG_BIT ((int)(sizeof(tulong)/sizeof(tchar)*TCHAR_BIT))

static bool ovflow_16(int digit, int bpi)
{
	if (TULONG_BIT - bpi == 3)
		if (digit > 7)
			return TRUE;
	if (TULONG_BIT - bpi == 2)
		if (digit > 3)
			return TRUE;
	if (TULONG_BIT - bpi == 1)
		if (digit > 1)
			return TRUE;
	return FALSE;
}

static bool is_digit_8_16(char c, int bpd)
{
	if (bpd == 3)
		if ((c >= '0') && (c <= '7'))
			return TRUE;
	if (bpd == 4)
		if (((c >= '0') && (c <= '9')) ||
		    ((c >= 'a') && (c <= 'f')) || ((c >= 'A') && (c <= 'F')))
			return TRUE;
	return FALSE;
}

static int digit_8_16(char c, int bpd)
{
	if (bpd == 3)
		return c - '0';
	if (bpd == 4) {
		if ((c >= '0') && (c <= '9'))
			return c - '0';
		else if ((c >= 'a') && (c <= 'f'))
			return c - 'a' + 10;
		else if ((c >= 'A') && (c <= 'F'))
			return c - 'A' + 10;
	}
	return 0;
}

enum ddr { FAIL, CNTIN, LAST };
static enum ddr dp2d(char c, int bpd, int *bpi, tulong * bs, tulong * res)
{
	int digit;
	tulong delta;
	if (!is_digit_8_16(c, bpd))
		return FAIL;
	digit = digit_8_16(c, bpd);
	if (ovflow_16(digit, *bpi))
		return FAIL;
	if ((TULONG_BIT <= *bpi) && (digit != 0))
		return FAIL;
	if ((TULONG_BIT <= *bpi) && (digit == 0))
		return CNTIN;
	delta = *bs * digit;
	if (*res <= (TULONG_MAX - delta))
		*res += delta;
	else
		return FAIL;
	*bpi += bpd;
	*bs <<= bpd;
	return CNTIN;
}

static enum ddr ddd(char c, tulong * bs, tulong * res)
{
	int dig;
	tulong delta;
	if (c < '0' || c > '9')
		return FAIL;
	dig = c - '0';
	if (TULONG_MAX / (*bs) < (unsigned)dig)
		return FAIL;
	delta = *bs * dig;
	if (*res <= (TULONG_MAX - delta))
		*res += delta;
	else
		return FAIL;
	if (TULONG_MAX / (*bs) < 10)
		return LAST;
	*bs *= 10;
	return CNTIN;
}

static int bpd(enum base cbase)
{
	switch (cbase) {
	case OCT:
		return 3;
	case HEX:
		return 4;
	default:
		return 0;
	}
}

static bool decode(char *src, int src_size, struct iconst *cn, enum base cbase)
{
	char c = 0;
	enum suff sf;
	int bpi = 0;
	tulong bs = 1, res = 0;
	sf = det_suff(src, src_size);
	src_size = trunk_size(src_size, sf) - 1;
	do {
		enum ddr dd;
		c = src[src_size--];
		if (cbase == OCT || cbase == HEX)
			dd = dp2d(c, bpd(cbase), &bpi, &bs, &res);
		else if (cbase == DEC)
			dd = ddd(c, &bs, &res);
		else
			return FALSE;
		switch (dd) {
		case FAIL:
			return FALSE;
		case CNTIN:
			continue;
		case LAST:
			if (src_size > 0)
				return FALSE;
			else
				continue;
		}
	} while (src_size >= 0);
	set_itype(res, cbase, sf, cn);
	return TRUE;
}

static bool num_cconst(char *src, size_t sz, struct iconst *cn)
{
	if (decode(src, sz, cn, OCT)) {
		if (cn->val.u < 128) {
			cn->type = CH_CONST;
			return TRUE;
		}
	}
	return FALSE;
}

static enum base det_base(char *src, size_t src_size)
{
	if (src_size == 0)
		return NOINT;
	if (!isdigit(src[0]))
		return NOINT;
	if (src_size == 1)
		return DEC;	/* wrong for src[0] == '0' but who cares */
	if (src_size > 2)
		if ((src[0] == '0') && ((src[1] == 'x') || (src[1] == 'X')))
			return HEX;
	assert(src_size >= 2);
	if (src[0] == '0')
		return OCT;
	return DEC;
}

STRG_C bool scan_iconst(char *src, size_t src_size, struct iconst *cn)
{
	enum base cbase;
	cbase = det_base(src, src_size);
	switch (cbase) {
	case OCT:
		return decode(src + 1, src_size - 1, cn, cbase);
	case HEX:
		return decode(src + 2, src_size - 2, cn, cbase);
	case DEC:
		return decode(src, src_size, cn, cbase);
	case NOINT:
		return FALSE;
	}
	return TRUE;
}

static bool symb_cconst(char c, struct iconst *cn)
{
	cn->type = CH_CONST;
	switch (c) {
	case 'n':
		cn->val.c = (tchar) '\n';
		return TRUE;
	case 't':
		cn->val.c = (tchar) '\t';
		return TRUE;
	case 'v':
		cn->val.c = (tchar) '\v';
		return TRUE;
	case 'b':
		cn->val.c = (tchar) '\b';
		return TRUE;
	case 'r':
		cn->val.c = (tchar) '\r';
		return TRUE;
	case 'f':
		cn->val.c = (tchar) '\f';
		return TRUE;
	case 'a':
		cn->val.c = (tchar) '\007';
		return TRUE;
	case '\\':
		cn->val.c = (tchar) '\\';
		return TRUE;
	case '\?':
		cn->val.c = (tchar) '\?';
		return TRUE;
	case '\'':
		cn->val.c = (tchar) '\'';
		return TRUE;
	case '\"':
		cn->val.c = (tchar) '\"';
		return TRUE;
	}
	if (c >= '0' && c <= '7') {
		cn->val.c = (tchar) ((int)c - (int)'0');
		return TRUE;
	}
	return FALSE;
}

static bool esc(char *src, size_t sz, struct iconst *cn)
{
	if (sz == 1)
		return symb_cconst(src[0], cn);
	return num_cconst(src, sz, cn);
}

static bool scan_cconst_nq(char *src, size_t sz, struct iconst *cn)
{
	if (sz == 1)
		switch (*src) {
		case '\'':
		case '\\':
			return FALSE;
		default:
			cn->type = CH_CONST;
			cn->val.c = (tchar) * src;
			return TRUE;
		}
	if (src[0] != '\\')
		return FALSE;
	src++;
	sz--;
	return esc(src, sz, cn);
}

STRG_C bool scan_cconst(char *src, size_t sz, struct iconst *cn)
{
	if (sz < 3)
		return FALSE;
	if (src[0] != '\'' && src[sz - 1] != '\'')
		return FALSE;
	src++;
	sz -= 2;
	return scan_cconst_nq(src, sz, cn);
}

static bool expect_alnum(struct token *t)
{
	char s[IDENT_LEN + 1];
	size_t sz = 0;
	int c;
	do {
		c = gch();
		s[sz++] = c;
		if (sz >= IDENT_LEN) {
			error("Exceeded alphanum capasity");
		}
	} while (isdigit(c) || is_c_letter(c));
	ungch(c);
	sz--;
	if (sz == 0)
		return FALSE;
	/* Now, string s[] is ready */
	if (scan_iconst(s, sz, &t->val.iconst)) {
		t->type = CONST_TOK;
		return TRUE;
	}
	t->type = scan_keyw(s, sz);
	if (NULL_TOK != t->type) {
		t->val.strlit = NULL;
		return TRUE;
	}
	t->type = IDENT_TOK;
	t->val.ident = add_sym(s, sz);
	return TRUE;
}

static bool expect(int c)
{
	int sym = gch();
	if (c == sym)
		return TRUE;
	ungch(sym);
	return FALSE;
}

static bool is_comment_start(void)
{
	if (expect('/')) {
		if (expect('*'))
			return TRUE;
		ungch('/');
	}
	return FALSE;
}

static void ignore_comment(void)
{
	int ch;
	do {
		if (expect('*'))
			if (expect('/'))
				return;
		ch = gch();
		if (EOF == ch)
			error("Unexpected EOF while scanning comment");
	} while (EOF != ch);
}

#define EXP_NEXT(NEXT, AO)\
	if (expect(NEXT)) { \
		*t = AO; \
		return TRUE; \
	}
static bool expect_operator(enum tok *t)
{
	int ch = gch();
	switch (ch) {
	case '{': *t = LBR; return TRUE;
	case '}': *t = RBR; return TRUE;
	case '[': *t = LSQ; return TRUE;
	case ']': *t = RSQ; return TRUE;
	case '(': *t = LPAR; return TRUE;
	case ')': *t = RPAR; return TRUE;
	case '*': *t = AST; return TRUE;
	case ',': *t = COMMA; return TRUE;
	case ';': *t = SC; return TRUE;
	case ':': *t = COL; return TRUE;
	case '?': *t = QM; return TRUE;
	case '+':
		EXP_NEXT('=', ADD_ASSIGN);
		EXP_NEXT('+', INC_OP);
		*t = PLUS;
		return TRUE;
	case '-':
		EXP_NEXT('=', SUB_ASSIGN);
		EXP_NEXT('-', DEC_OP);
		EXP_NEXT('>', PTR_OP);
		*t = MINUS;
		return TRUE;
	case '/':
		EXP_NEXT('=', DIV_ASSIGN);
		*t = SLASH;
		return TRUE;
	case '%':
		EXP_NEXT('=', MOD_ASSIGN);
		*t = PERCENT;
		return TRUE;
	case '~':
		*t = TILDE;
		return TRUE;
	case '&':
		EXP_NEXT('=', AND_ASSIGN);
		EXP_NEXT('&', AND_OP);
		*t = AMP;
		return TRUE;
	case '|':
		EXP_NEXT('=', OR_ASSIGN);
		EXP_NEXT('|', OR_OP);
		*t = OR_OP;
		return TRUE;
	case '^':
		EXP_NEXT('=', XOR_ASSIGN);
		*t = XOR;
		return TRUE;
	case '!':
		EXP_NEXT('=', NE_OP);
		*t = EM;
		return TRUE;
	case '=':
		EXP_NEXT('=', EQ_OP);
		*t = EQS;
		return TRUE;
	case '.':
		if (expect('.')) {
			if (expect('.')) {
				*t = ELLIPSIS;
				return TRUE;
			}
		}
		*t = DOT;
		return TRUE;
	case '<':
		if (expect('<')) {
			if (expect('=')) {
				*t = LEFT_ASSIGN;
				return TRUE;
			}
			*t = LEFT_OP;
			return TRUE;
		}
		EXP_NEXT('=', LE_OP);
		*t = LESS;
		return TRUE;
	case '>':
		if (expect('>')) {
			if (expect('=')) {
				*t = RIGHT_ASSIGN;
				return TRUE;
			}
			*t = RIGHT_OP;
			return TRUE;
		}
		EXP_NEXT('=', GE_OP);
		*t = MORE;
		return TRUE;
	}
	ungch(ch);
	return FALSE;
}

#define N_LM_FLAGS 4
static bool lm_flags[N_LM_FLAGS];

static bool linemarkers(void)
{
	/* # 474 "/usr/include/features.h" 2 3 4 */
	/* hash and space are eaten already */
	int i, lfl[4];
	int res = scanf("%d %s %d %d %d %d", &lineno, fname,
			&lfl[0], &lfl[1], &lfl[2], &lfl[3]);
	if (2 > res)
		error("Linemarkers error scanning line# and file name");
	memset(lm_flags, 0, sizeof(lm_flags));
	for (i = 0; i < res - 2; i++) {
		lm_flags[lfl[i] - 1] = TRUE;
	}
	col = 1;
	return TRUE;
}

static bool pp(void)
{
	error("Preprocessor feature is not implemented");
	return FALSE;
}

static bool expect_pp(void)
{
	if (1 == col) {
		if (expect('#')) {
			if (expect(' ')) {
				return linemarkers();
			} else {
				return pp();
			}
		}
	}
	return FALSE;
}

static void skip_wsp(void)
{
	int ch;
	do {
		ch = gch();
	} while (isblank(ch) || '\n' == ch);
	ungch(ch);
}

#define CCHAR_BUF_LEN 8
static bool expect_cconst(struct token *tok)
{
	char buf[CCHAR_BUF_LEN];
	size_t sz = 1;
	int ch = gch();
	if ('\'' != ch) {
		ungch(ch);
		return FALSE;
	}
	buf[0] = '\'';
	do {
		ch = gch();
		if (sz >= CCHAR_BUF_LEN) {
			error("Exceeded char buffer capasity");
		}
		buf[sz++] = ch;
		if (EOF == ch) {
			error("Unexpected EOF while scanning char const");
		}
	} while ('\'' != ch);
	buf[sz] = ch;
	/* no ungch() at the end, because it will return the closing "'" */
	if (scan_cconst(buf, sz, &tok->val.iconst)) {
		tok->type = CONST_TOK;
		return TRUE;
	}
	return FALSE;
}

static int escape_char(void)
{
	char buf[CCHAR_BUF_LEN];
	size_t sz = 0;
	struct iconst cn;
	int ch = gch();
	if (is_digit_8_16(ch, 3)) {
		do {
			buf[sz++] = ch;
			ch = gch();
		} while (is_digit_8_16(ch, 3));
		ungch(ch);
	} else {
		sz = 1;
		buf[0] = ch;
	}
	if (esc(buf, sz, &cn))
		return cn.val.c;
	buf[sz] = '\0';
	error("Wrong escape sequence: %s", buf);
	return -1;
}

/* This value is thoroughly investigated by Balda, MSc */
#define STRLIT_BUF_LEN 512

static bool expect_sconst(struct token *t)
{
	char buf[STRLIT_BUF_LEN];
	size_t sz = 0;
	int ch = gch();
	if ('"' != ch) {
		ungch(ch);
		return FALSE;
	}
	do {
		ch = gch();
		if (EOF == ch)
			error("Unexpected EOF while scanning string const");
		if ('\\' == ch) {
			if (expect('\n'))
				continue;
			ch = escape_char();
			if (ch < 0)
				error("Expect newline or escape character after \\");
		}
		buf[sz++] = ch;
	} while ('"' != ch);
	t->type = STRLIT_TOK;
	t->val.strlit = add_strlit(buf, sz);
	return TRUE;
}

extern void next(struct token *t)
{
	t->type = NULL_TOK;
	t->val.ident = NULL;
start:
	skip_wsp();
	if (expect_pp())
		return;
	if (expect(EOF)) {
		t->type = EOF_TOK;
		return;
	}
	if (is_comment_start()) {
		ignore_comment();
		goto start;		/* scan again to find next token */
	} else if (expect_operator(&t->type)) {
	} else if (expect_cconst(t)) {
	} else if (expect_sconst(t)) {
	} else if (expect_alnum(t)) {
	} else {
		error("Unknown symbol \\%03o", getchar());
	}
	return;
}
