#ifndef TABLE_H
#define TABLE_H
#include <stddef.h>
#include "bool.h"

extern bool typedef_flag;
extern bool save_sym_flag;

extern char *add_sym(char *const, const size_t);
extern char *add_strlit(char *const, const size_t);

extern void print_tab_diag(void);

#endif /* TABLE_H */
