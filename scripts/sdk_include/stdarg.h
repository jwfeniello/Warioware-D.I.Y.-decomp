#ifndef WWDIY_STDARG_H
#define WWDIY_STDARG_H
#ifdef WWDIY_ARM_VARARGS
#include "../../tools/pokebw2/include/stdarg.h"
#else
typedef char *va_list;
#endif
#endif
