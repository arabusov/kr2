#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <sys/types.h>
#include <unistd.h>

#include "alloc.h"
#include "tok.h"
#include "bool.h"
#include "types.h"
#include "table.h"
#include "scan.h"
#include "utils.h"

#define BUFLEN 24
struct tup {
	unsigned long in_val;
	int is_int_const;
	int base;
	enum iconst_type ct;
	char in_str[BUFLEN];
	tulong val;
};

static void conf_tup(struct tup *s)
{
	assert(sizeof(unsigned long) >= sizeof(tulong));
	switch (s->base) {
	case 10:
		sprintf(s->in_str, "%lu", (unsigned long)s->in_val);
		break;
	case 16:
		sprintf(s->in_str, "0x%lx", (unsigned long)s->in_val);
		break;
	case 8:
		sprintf(s->in_str, "0%lo", (unsigned long)s->in_val);
		break;
	default:
		fprintf(stderr, "Internal test error\n");
		exit(EXIT_FAILURE);
	}
}

static bool asrt_io(tulong i, tulong o)
{
	bool res = (i == o);
	if (!res)
		printf(" fail: %" TARGlu " (in) != %" TARGlu " (out) ", i, o);
	return res;
}

static int asrt_v(enum iconst_type t, tulong i1, union iconst_val *i2)
{
	switch (t) {
	case INT_CONST:
		return asrt_io(i1, i2->i);
	case UINT_CONST:
		return asrt_io(i1, i2->u);
	case LONG_CONST:
		return asrt_io(i1, i2->l);
	case ULONG_CONST:
		return asrt_io(i1, i2->ul);
	default:
		return FALSE;
	}
	return FALSE;
}

struct tup tp[] = {
	{ 0, FALSE, 10, INT_CONST, "400094967296", 0 },
	{ 017777, TRUE, 8, INT_CONST, "", 0 },
	{ 0x7bcd, TRUE, 16, INT_CONST, "", 0 },
	{ 1264, TRUE, 10, INT_CONST, "", 0 },
	{ 1284, TRUE, 10, INT_CONST, "", 0 },
	{ 32767, TRUE, 10, INT_CONST, "", 0 },
	{ 0x7fff, TRUE, 10, INT_CONST, "0x7fff", 0 },
	{ 077777, TRUE, 10, INT_CONST, "077777", 0 },
	{ 32767, TRUE, 10, LONG_CONST, "32767l", 0 },
	{ 32767, TRUE, 10, UINT_CONST, "32767u", 0 },
	{ 32767, TRUE, 10, UINT_CONST, "32767U", 0 },
	{ 32767, TRUE, 10, ULONG_CONST, "32767ul", 0 },
	{ 65535, TRUE, 10, LONG_CONST, "", 0 },
	{ 0xffff, TRUE, 10, UINT_CONST, "0xffff", 0 },
	{ 65535l, TRUE, 10, LONG_CONST, "65535l", 0 },
	{ 65535u, TRUE, 10, UINT_CONST, "65535u", 0 },
	{ 65536, TRUE, 10, LONG_CONST, "", 0 },
	{ 2147483647, TRUE, 10, LONG_CONST, "", 0 },
	{ 2147483647u, TRUE, 10, ULONG_CONST, "2147483647u", 0 },
	{ 2147483648u, TRUE, 10, ULONG_CONST, "", 0 },
	{ 4294967295u, TRUE, 10, ULONG_CONST, "", 0 },
	{ 0, FALSE, 10, INT_CONST, "4294967296", 0 },
	{ 0, FALSE, 10, INT_CONST, "4000094967296", 0 },
	{ 0, FALSE, 0, INT_CONST, "0x100000000", 0 },
	{ 0xffffffff, TRUE, 16, ULONG_CONST, "", 0 },
	{ 0x12fb, TRUE, 16, INT_CONST, "", 0 },
	{ 0x7fff, TRUE, 16, INT_CONST, "", 0 },
	{ 0x8000, TRUE, 16, UINT_CONST, "0x8000", 0 },
	{ 0, FALSE, 0, INT_CONST, "08000", 0 },
	{ 0, TRUE, 8, INT_CONST, "0000", 0 },
	{ 0, TRUE, 10, INT_CONST, "0", 0 },
	{ 0x0000, TRUE, 16, INT_CONST, "0x0000", 0 },
	{ 01, TRUE, 8, INT_CONST, "01", 0 },
	{ 1, TRUE, 10, INT_CONST, "1", 0 },
	{ 0x0001, TRUE, 16, INT_CONST, "0x0001", 0 },
	{ 0xabcd, TRUE, 16, UINT_CONST, "0xabcd", 0 },
	{ 0x12fbu, TRUE, 16, UINT_CONST, "0x12fbu", 0 },
	{ 0xabcdef, TRUE, 16, LONG_CONST, "0xabcdef", 0 },
	{ 0x12fbl, TRUE, 16, LONG_CONST, "0x12fbl", 0 },
	{ 0x12fblu, TRUE, 16, ULONG_CONST, "0x12fblu", 0 },
	{ 0x12fbul, TRUE, 16, ULONG_CONST, "0x12fbul", 0 },
	{ 0x12fbUL, TRUE, 16, ULONG_CONST, "0x12fbUL", 0 },
	{ 0x12FbUL, TRUE, 16, ULONG_CONST, "0x12FbUL", 0 },
	{ 0x12FbUl, TRUE, 16, ULONG_CONST, "0x12FbUl", 0 },
	{ 0x12F00blU, TRUE, 16, ULONG_CONST, "0x12F00blU", 0 },
	{ 0x12F00b, TRUE, 16, LONG_CONST, "0x12F00b", 0 },
	{ 0, FALSE, 0, INT_CONST, "076543212345", 0 },
	{ 0, FALSE, 0, INT_CONST, "066543212345", 0 },
	{ 0, FALSE, 0, INT_CONST, "056543212345", 0 },
	{ 0, FALSE, 0, INT_CONST, "040000000000", 0 },
	{ 037777777777, TRUE, 8, ULONG_CONST, "037777777777", 0 },
	{ 017777777777, TRUE, 8, LONG_CONST, "017777777777", 0 },
	{ 036543212345, TRUE, 8, ULONG_CONST, "036543212345", 0 },
	{ 012345, TRUE, 8, INT_CONST, "012345", 0 },
	{ 077777, TRUE, 8, INT_CONST, "077777", 0 },
	{ 0177777, TRUE, 8, UINT_CONST, "0177777", 0 },
	{ 0177777u, TRUE, 8, UINT_CONST, "0177777u", 0 },
	{ 0177777l, TRUE, 8, LONG_CONST, "0177777l", 0 },
	{ 0177777ul, TRUE, 8, ULONG_CONST, "0177777ul", 0 },
	{ 0177777lu, TRUE, 8, ULONG_CONST, "0177777lu", 0 },
	{ 01777777, TRUE, 8, LONG_CONST, "01777777", 0 },
	{ 01777777l, TRUE, 8, LONG_CONST, "01777777l", 0 },
	{ 01777777ul, TRUE, 8, ULONG_CONST, "01777777ul", 0 },
	{ 01777777lu, TRUE, 8, ULONG_CONST, "01777777lu", 0 },
	{ 01777777lu, TRUE, 8, ULONG_CONST, "0001777777lu", 0 },
	{ 0, FALSE, 0, INT_CONST, "0777777777777", 0 }
};

extern int test_iconst(void)
{
	struct iconst cn;
	unsigned long n_t = sizeof(tp) / sizeof(struct tup);
	unsigned long n_succ = 0;
	unsigned i;
	for (i = 0; i < n_t; i++) {
		int a1, a2, a3 = FALSE;
		bool res;
		char *s;
		unsigned long tp_len;
		if (tp[i].is_int_const && tp[i].in_str[0] == '\0'
		    && tp[i].base != 0) {
			conf_tup(&tp[i]);
		}
		tp_len = strlen(tp[i].in_str);
		s = tp[i].in_str;
		res = scan_iconst(s, tp_len, &cn);
		a1 = asrt_io(tp[i].is_int_const, res);
		if (!a1) {
			printf("[%d/%lu] (1: %s)\n", i + 1, n_t, s);
			continue;
		}
		if (res) {
			a2 = asrt_io(tp[i].ct, cn.type);
			if (!a2) {
				printf("[%d/%lu] (2: %s)\n", i + 1, n_t, s);
				continue;
			}
			a3 = asrt_v(tp[i].ct, tp[i].in_val, &cn.val);
			if (!a3) {
				printf("[%d/%lu] (3: %s)\n", i + 1, n_t, s);
				continue;
			}
		}
		n_succ++;
	}
	if (n_succ == n_t) {
		return TRUE;
	}
	printf("Integer constant: failed (%lu/%lu)\n", n_t - n_succ, n_t);
	return n_succ == n_t ? TRUE : FALSE;
}

struct test_tup {
	char *uinp;
	bool is_chrconst;
	enum iconst_type type;
	int val;
};

static int single_test(struct test_tup *tup)
{
	size_t sz = strlen(tup->uinp);
	struct iconst cn;
	bool res = scan_cconst(tup->uinp, sz, &cn);
	if (tup->is_chrconst != res)
		return FALSE;
	if (res)		/* also test the result value */
		if ((tchar)tup->val == (tchar)cn.val.c)
			return TRUE;
	return TRUE;
}

static struct test_tup char_tests[] = {
	{ "\'a\'", 1, CH_CONST, 'a' },
	{ "\'?\'", 1, CH_CONST, '?' },
	{ "\'ab\'", 0, NOT_CONST, '\0' },
	{ "\'\\n\'", 1, CH_CONST, '\n' },
	{ "\'\\v\'", 1, CH_CONST, '\v' },
	{ "\'\\a\'", 1, CH_CONST, '\007' },
	{ "\'\\t\'", 1, CH_CONST, '\t' },
	{ "\'\\n\'", 1, CH_CONST, '\n' },
	{ "\'\\?\'", 1, CH_CONST, '\?' },
	{ "\'\\0\'", 1, CH_CONST, '\0' },
	{ "\'\\1\'", 1, CH_CONST, '\1' },
	{ "\'\\12\'", 1, CH_CONST, '\12' },
};

extern int test_chrconst(void)
{
	const unsigned long n_tests = sizeof(char_tests) / sizeof(struct test_tup);
	unsigned i, n_fails = 0;
	for (i = 0; i < n_tests; i++) {
		if (single_test(char_tests + i) == FALSE) {
			printf("(%d/%lu) failed. User input is %s\n", i + 1, n_tests, char_tests[i].uinp);
			n_fails++;
		}
	}
	return n_fails == 0;
}

static struct ktest {
	char *str;
	enum tok class;
} keyw_tests[] = {
	{ "", NULL_TOK },		/* C23 */
	{ "a", NULL_TOK },		/* C23 */
	{ "alignas", NULL_TOK },	/* C23 */
	{ "alignof", NULL_TOK },	/* C23 */
	{ "auto", AUTO },
	{ "bool", NULL_TOK },		/* C23 */
	{ "break", BREAK },
	{ "case", CASE },
	{ "const", CONST },
	{ "constexpr", NULL_TOK },	/* C23 */
	{ "continue", CONTINUE },
	{ "default", DEFAULT },
	{ "do", DO },
	{ "double", DOUBLE },
	{ "else", ELSE },
	{ "enum", ENUM },
	{ "extern", EXTERN },
	{ "false", NULL_TOK },		/* C23 */
	{ "float", FLOAT },
	{ "for", FOR },
	{ "goto", GOTO },
	{ "if", IF },
	{ "int", INT },
	{ "inline", NULL_TOK },		/* C99 */
	{ "long", LONG },
	{ "nullptr", NULL_TOK },	/* C23 */
	{ "register", REGISTER },
	{ "return", RETURN },
	{ "restrict", NULL_TOK },	/* C99 */
	{ "short", SHORT },
	{ "signed", SIGNED },
	{ "sizeof", SIZEOF },
	{ "static", STATIC },
	{ "static_assert", NULL_TOK },	/* C23 */
	{ "struct", STRUCT },
	{ "switch", SWITCH },
	{ "thread_local", NULL_TOK },	/* C23 */
	{ "true", NULL_TOK },		/* C23 */
	{ "typedef", TYPEDEF },
	{ "typeof", NULL_TOK },		/* C23 */
	{ "typeof_unqual", NULL_TOK },	/* C23 */
	{ "union", UNION },
	{ "unsigned", UNSIGNED },
	{ "void", VOID },
	{ "volatile", VOLATILE },
	{ "while", WHILE },
	{ "_Bool", NULL_TOK },		/* C99 */
	{ "_Complex", NULL_TOK },	/* C99 */
	{ "_Imaginary", NULL_TOK },	/* C99 */
};

static int single_kwtest(struct ktest *tup)
{
	enum tok res = scan_keyw(tup->str, strlen(tup->str));
	if (tup->class == res)
		return TRUE;
	return FALSE;
}

extern int test_keyw(void)
{
	unsigned long n_tests = sizeof(keyw_tests) / sizeof(struct ktest);
	unsigned i, n_fails = 0;
	for (i = 0; i < n_tests; i++) {
		if (single_kwtest(keyw_tests + i) == FALSE) {
			printf("(%u/%lu) failed. User input is %s\n",
			       i + 1, n_tests, (keyw_tests + i)->str);
			n_fails++;
		}
	}
	return n_fails == 0;
}

#define TEST(f) (n_tests++, (f() == TRUE) ? 1 : 0)

extern int fake_stdin(int (*test_foo)(void), const char *input)
{
	pid_t pid;
	int fds[2];
	int res = 0;

	pipe(fds);
	pid = fork();
	if (0 == pid) {
		dup2(fds[1], 1);
		close(fds[0]);
		puts(input);
		close(fds[1]);
		exit(0);
	}
	dup2(fds[0], 0);
	close(fds[1]);
	res = test_foo();
	close(fds[0]);
	return res;
}

const char *test_input =
/*  1 */ "int main(void)\n"
/*  2 */ "{\n"
/*  3 */ "\tint a = 1, b = 0, tmp; /* variables */\n"
/*  4 */ "\twhile (b < 32000) { \n"
/*  5 */ "\t\tprintf(\"%d\"\n, b);\n"
/*  6 */ "\t\ttmp = a;\n"
/*  7 */ "\t\ta = a + b;\n"
/*  8 */ "\t\tb = tmp;\n"
/*  9 */ "\t}\n"
/* 10 */ "\treturn (0);\n"
/* 11 */ "}\n";
enum tok etypes[] = {
	/*  1 */ INT, IDENT_TOK, LPAR, VOID, RPAR,
	/*  2 */ LBR,
	/*  3 */ INT, IDENT_TOK, EQS, CONST_TOK, COMMA,
IDENT_TOK, EQS, CONST_TOK, COMMA, IDENT_TOK, SC,
	/*  4 */ WHILE, LPAR, IDENT_TOK, LESS, CONST_TOK,
RPAR, LBR,
	/*  5 */ IDENT_TOK, LPAR, STRLIT_TOK, COMMA, IDENT_TOK,
RPAR, SC,
	/*  6 */ IDENT_TOK, EQS, IDENT_TOK, SC,
	/*  7 */ IDENT_TOK, EQS, IDENT_TOK, PLUS, IDENT_TOK,
SC,
	/*  8 */ IDENT_TOK, EQS, IDENT_TOK, SC,
	/*  9 */ RBR,
	/* 10 */ RETURN, LPAR, CONST_TOK, RPAR, SC,
	/* 11 */ RBR,
		 EOF_TOK
};

int run_lexer()
{
	struct token tok;
	int i = 0;
	do {
		next(&tok);
		if (tok.type != etypes[i]) {
			fprintf(stderr, "wrong tok at %d pos\n", i);
			print_token(&tok);
			return FALSE;
		}
		i++;
	} while ((EOF_TOK != tok.type) && (NULL_TOK != tok.type));
	print_tab_diag();
	print_alloc_diag();
	return TRUE;
}

int test_lexer()
{
	return fake_stdin(run_lexer, test_input);
}

int main(void)
{
	int n_tests = 0;
	int n_succ = 0;
	n_succ += TEST(test_iconst);
	n_succ += TEST(test_chrconst);
	n_succ += TEST(test_keyw);
	n_succ += TEST(test_lexer);
	printf("Total scan test stat: passed %d/%d\n", n_succ, n_tests);
	return 0;
}
