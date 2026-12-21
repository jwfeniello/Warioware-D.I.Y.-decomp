#include "wwdiy/nitro_libs.h"

extern void OperatorDelete_02002878(void *memory);

/* basic_string<char>: up to 10 characters are in the object itself. */
typedef struct LongString {
    volatile u32 isLong : 1;       /* 0x00 */
    u32 capacity : 31;
    u32 size;                      /* 0x04 */
    char *volatile text;           /* 0x08 */
} LongString;

LongString *StringDestruct(LongString *string) {
    if (string->isLong) {
        OperatorDelete_02002878(string->text);
    }
    return string;
}
