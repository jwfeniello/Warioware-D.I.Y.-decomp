/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TP_GetLatestIndexInAuto main_0209ad28_usa_typed_bounded
#define gTPWork target_021d6670
/* NAMES END */
#include "wwdiy/nitro_libs.h"

typedef struct TPWork {
    u8 unused00[0x10];
    u16 index;                     /* 0x10 */
} TPWork;
extern TPWork gTPWork;

/* Which entry of the sampling buffer the ARM7 wrote last. */
u16 TP_GetLatestIndexInAuto(void) {
    return gTPWork.index;
}
