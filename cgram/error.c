#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "io.h"

void error(const char *str, ...)
{
        va_list args;
	fprintf(stderr, "Error (%s) %d:%d: ", fname, lineno, col);
        va_start(args, str);
	vfprintf(stderr, str, args);
        fprintf(stderr, "\n");

	if (curr_str[0] != '\0')
		fprintf(stderr, "Error line:\n%s", curr_str);

        exit(EXIT_FAILURE);
}


