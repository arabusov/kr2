#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "alloc.h"
#include "table.h"
#include "error.h"

size_t allocated;
void *my_malloc(size_t sz)
{
	allocated += sz;
	return(malloc(sz));
}

char *save_str(const char *src, const size_t sz)
{
	char *storage;
	storage = (char *)my_malloc(sz + 1);
	if (NULL == storage)
		error("Out of memory");
	memcpy(storage, src, sz);
	storage[sz] = '\0';
	return storage;
}

void print_alloc_diag(void)
{
	printf("Allocated memory on heap: %10lu\n", allocated);
}
