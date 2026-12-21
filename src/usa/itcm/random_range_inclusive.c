#include "wwdiy/microgame_engine.h"

/* _u32_div_f (0x020b4174) returns the quotient in r0 and the remainder in
 * r1. Declared as returning a 64-bit value, the remainder is its high word. */
extern unsigned long long target_020b4174_pair();
#define REMAINDER(pair) ((unsigned int)((unsigned long long)(pair) >> 32))
unsigned int NextMicrogameRandomValue(RandomState *random);

/* Returns a random value from low to high, both included. The two routines
 * are identical. */
int RandomRangeInclusive_01ff8090(RandomState *random, int low, int high) {
    return low + REMAINDER(target_020b4174_pair(NextMicrogameRandomValue(random), (high - low) + 1));
}

/* The same as RandomRangeInclusive_01ff8090. */
int RandomRangeInclusive_01ff80b4(RandomState *random, int low, int high) {
    return low + REMAINDER(target_020b4174_pair(NextMicrogameRandomValue(random), (high - low) + 1));
}
