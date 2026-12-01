#ifndef WWDIY_STDLIB_H
#define WWDIY_STDLIB_H
#include <stddef.h>
int abs(int);
int atoi(const char *);
long strtol(const char *, char **, int);
unsigned long strtoul(const char *, char **, int);
void *malloc(size_t);
void *realloc(void *, size_t);
void *calloc(size_t, size_t);
void free(void *);
void qsort(void *, size_t, size_t, int (*)(const void *,const void *));
#endif
