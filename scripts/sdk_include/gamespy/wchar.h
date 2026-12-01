#ifndef WWDIY_GAMESPY_WCHAR_H
#define WWDIY_GAMESPY_WCHAR_H
#include <stddef.h>
#ifndef __cplusplus
typedef unsigned short wchar_t;
#endif
size_t wcslen(const wchar_t *);
wchar_t *wcscpy(wchar_t *, const wchar_t *);
int wcscmp(const wchar_t *, const wchar_t *);
#endif
