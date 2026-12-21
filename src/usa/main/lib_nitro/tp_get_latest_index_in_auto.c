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
