/* Host versions of the DS library routines the microgame engine calls.
   On the DS these come from the CodeWarrior runtime and NitroSDK. */
#include <math.h>
#include <string.h>
#include "fake_io.h"

unsigned char wwdiy_io[0x1000];

/* CodeWarrior runtime division (quotient only is used by the engine). */
int target_020b3f68(int a, int b) { return b ? a / b : 0; }               /* _s32_div_f */
unsigned target_020b4174(unsigned a, unsigned b) { return b ? a / b : 0; } /* _u32_div_f */
int target_020a7c48(int v) { return v < 0 ? -v : v; }                      /* abs */

/* Memory helpers. */
void target_0209561c(void *dst, int value, unsigned size) { memset(dst, value, size); } /* MI_CpuFill8 */
void target_020b68d0(void *dst, unsigned size) { memset(dst, 0, size); }               /* MemClear */
void target_02095568(unsigned value, void *dst, unsigned size) {                       /* MI_CpuFill32 */
    unsigned *p = (unsigned *)dst;
    for (unsigned i = 0; i < size / 4; ++i) p[i] = value;
}
void target_020a8c44(void *dst, const void *src, unsigned n) { memcpy(dst, src, n); } /* memcpy */

/* FX_Atan2: atan2(y, x) as fx16, radians * 4096. */
int target_0208f860(int y, int x) { return (int)lround(atan2((double)y, (double)x) * 4096.0); }

/* Square root unit: SQRTCNT at +0x2b0 (bit 0: 64-bit input), result at
   +0x2b4, input at +0x2b8. The engine writes the input, then calls this. */
unsigned target_02032284(void) { /* WaitSqrtResult */
    unsigned short control;
    unsigned long long value;
    memcpy(&control, wwdiy_io + 0x2b0, 2);
    memcpy(&value, wwdiy_io + 0x2b8, 8);
    if (!(control & 1)) value &= 0xffffffffu;
    unsigned long long r = (unsigned long long)sqrtl((long double)value);
    while (r * r > value) --r;
    while ((r + 1) * (r + 1) <= value) ++r;
    unsigned result = (unsigned)r;
    memcpy(wwdiy_io + 0x2b4, &result, 4);
    return result;
}

/* The same division seen by m2c as a pair: quotient in the low word (r0),
   remainder in the high word (r1). */
unsigned long long target_020b4174_pair(unsigned a, unsigned b) {
    unsigned q = b ? a / b : 0, r = b ? a % b : a;
    return (unsigned long long)r << 32 | q;
}
