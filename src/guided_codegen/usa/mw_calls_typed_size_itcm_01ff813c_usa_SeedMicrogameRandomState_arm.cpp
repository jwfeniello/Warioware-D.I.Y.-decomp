// Seeds the generator with the standard 64-bit LCG constants (the same pair
// the Nintendo DS SDK uses for MATH_Rand32).
#include "wwdiy/microgame.h"

extern "C" void itcm_01ff813c_usa_SeedMicrogameRandomState(RandomState *r,
                                                           unsigned seed) {
  r->state = seed;
  r->multiplier = 0x5d588b656c078965ULL;
  r->increment = 0x269ec3ULL;
}
