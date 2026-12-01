#include "types.h"
#include "ansi_fp.h"
#include "strtold.h"
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


double strtod(const char *str, char **end) {
    double value;
    int count;
    int overflow;
    __InStringStruct isc;

    isc.NextChar = str;
    isc.NullCharDetected = 0;
    value = __strtold(0x7FFFFFFF, __StringRead, &isc, &count, &overflow);
    if (end != NULL) {
        *end = (char *)str + count;
    }
    double magnitude = fabs(value);
    if (overflow || ((value != 0.0) && (magnitude < DBL_MIN || magnitude > DBL_MAX))) {
        errno = ERANGE;
    }
    return value;
}
