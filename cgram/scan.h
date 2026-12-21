#ifndef SCAN_H
#define SCAN_H

#include "tok.h"

extern void next(struct token *t);

#ifdef TESTS
#include "bool.h"
extern bool scan_iconst(char *, size_t, struct iconst *);
extern bool scan_cconst(char *, size_t, struct iconst *);
extern enum tok scan_keyw(char *s, size_t sz);
#endif /* TESTS */

#endif /* SCAN_H */
