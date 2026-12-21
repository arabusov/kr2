#include <stdio.h>
#include <string.h>
#include "bool.h"
#include "error.h"
#include "io.h"

#define COL_LIM 511
char curr_str[COL_LIM + 1];
int lineno = 1, col = 1, prev_line_col = 0;

#define FNAME_LIM 256
char fname[FNAME_LIM];

int gch(void)
{
	int ch;
	ch = getchar();
	if ('\n' == ch) {
		lineno++;
		prev_line_col = col;
		col = 1;
		memset(curr_str, 0, COL_LIM);
		return ch;
	}
	if (EOF == ch)
		return EOF;
	curr_str[col - 1] = ch;
	col++;
	if (col > COL_LIM)
		error("Column limit exceeded");
	return ch;
}

void ungch(int ch)
{
	if (EOF == ch)
		return;
	ungetc(ch, stdin);
	if ('\n' != ch) {
		col--;
		if (col < 0)
			error("Column number below zero");
	} else {
		lineno--;
		col = prev_line_col;
		if (lineno < 0)
			error("Line number below zero");
	}
}
