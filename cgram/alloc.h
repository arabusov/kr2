#ifndef ALLOC_H
#define ALLOC_H

extern size_t allocated;
extern void *my_malloc(size_t sz);
extern char *save_str(const char *src, size_t sz);

#endif /* ALLOC_H */
