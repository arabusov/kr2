#include <string.h>
#include <stdio.h>
#include "bool.h"
#include "error.h"
#include "table.h"
#include "alloc.h"

/* These values are thoroughly investigated by Balda, MSc */
#define SYMTAB_LEN	512
#define STRLITTAB_LEN	128 
#define TYPETAB_LEN	 32

bool typedef_flag = FALSE;
bool save_sym_flag = TRUE;

char *symtab[SYMTAB_LEN];
int sti = 0;

char *typetab[TYPETAB_LEN];
int tti = 0;

char *strlit[STRLITTAB_LEN];
int sli = 0;

size_t mu_symtab, mu_typetab, mu_strlit;

char *find_sym(char *const tab[], int tab_sz, char *const s, size_t sz)
{
	int i;
	for (i = 0; i < tab_sz; i++) {
		if (0 == strncmp(tab[i], s, sz))
			return tab[i];
	}
	return NULL;
}

char *add_sym(char *const name, const size_t sz)
{
	if (typedef_flag) {
		if (tti >= TYPETAB_LEN)
			error ("Exceeded internal storage for types table");
		if (save_sym_flag) {
			typetab[tti] = save_str(name, sz);
			mu_typetab += sz;
			return typetab[tti++];
		} else {
			return find_sym(typetab, tti+1, name, sz);
		}
	} else {
		if (sti >= SYMTAB_LEN)
			error("Exceeded internal storage for symbols table");
		if (save_sym_flag) {
			symtab[sti] = save_str(name, sz);
			mu_symtab += sz;
			return symtab[sti++];
		} else {
			return find_sym(symtab, sti+1, name, sz);
		}
	}
}

char *add_strlit(char *const s, const size_t sz)
{
	if (sli >= STRLITTAB_LEN)
		error("Exceeded internal storage for string literals");
	strlit[sli] = save_str(s, sz);
	mu_strlit += sz;
	return strlit[sli++];
}

void print_tab_diag(void)
{
	printf("Diagnostics for various tables:\n");
	printf("-------------------------------------\n");
	printf("Table          | %8s | %8s\n", "#rec", "size");
	printf("-------------------------------------\n");
	printf("Symbols Table  | %8d | %8lu\n", sti, mu_symtab);
	printf("Types Table    | %8d | %8lu\n", tti, mu_typetab);
	printf("String literals| %8d | %8lu\n", sli, mu_strlit);
	printf("-------------------------------------\n");
}
