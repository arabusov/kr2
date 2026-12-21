#include "bool.h"
#include "error.h"
#include "table.h"
#include "alloc.h"

/* These values are thoroughly investigated by Balda, MSc */
#define SYMTAB_LEN	512
#define STRLITTAB_LEN	128 
#define TYPETAB_LEN	 32

bool typedef_flag = FALSE;

char *symtab[SYMTAB_LEN];
int sti = 0;

char *typetab[TYPETAB_LEN];
int tti = 0;

char *strlit[STRLITTAB_LEN];
int sli = 0;

char *add_sym(char *const name, const size_t sz)
{
	if (typedef_flag) {
		if (tti >= TYPETAB_LEN)
			error ("Exceeded internal storage for types table");
		typetab[tti] = save_str(name, sz);
		return typetab[tti++];
	} else {
		if (sti >= SYMTAB_LEN)
			error("Exceeded internal storage for symbols table");
		symtab[sti] = save_str(name, sz);
		return symtab[sti++];
	}
}

char *add_strlit(char *const s, const size_t sz)
{
	if (sli >= STRLITTAB_LEN)
		error("Exceeded internal storage for string literals");
	strlit[sli] = save_str(s, sz);
	return strlit[sli++];
}
