#ifndef WWDIY_STDIO_H
#define WWDIY_STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef struct __file_handle FILE;
#define FILENAME_MAX 256
#define EOF (-1)
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
FILE *fopen(const char *,const char *);
int fclose(FILE *);
int fseek(FILE *,long,int);
long ftell(FILE *);
size_t fread(void *,size_t,size_t,FILE *);
size_t fwrite(const void *,size_t,size_t,FILE *);
int sprintf(char *, const char *, ...);
int snprintf(char *, size_t, const char *, ...);
int vsprintf(char *, const char *, va_list);
int vsnprintf(char *, size_t, const char *, va_list);
int sscanf(const char *, const char *, ...);
#endif
