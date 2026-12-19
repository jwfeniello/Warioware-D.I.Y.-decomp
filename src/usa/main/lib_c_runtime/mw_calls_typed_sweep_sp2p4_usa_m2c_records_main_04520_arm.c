/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringDestruct main_020b18b4_usa_m2c_records_sweep_sp2p4_volatile
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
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
