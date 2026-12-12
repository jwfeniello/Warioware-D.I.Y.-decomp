/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NextMicrogameRandomValue itcm_01ff8024_usa_NextMicrogameRandomValue
/* NAMES END */
// Returns the next 32-bit random value: the next entry of a fixed sequence,
// or the high word of the next LCG state.
#include "wwdiy/microgame.h"

extern "C" unsigned NextMicrogameRandomValue(RandomState *r) {
  if (r->sequence) {
    unsigned value = r->sequence[r->index];
    ++r->index;
    r->index %= r->count;
    return value;
  }
  r->state = r->multiplier * r->state + r->increment;
  return (unsigned)(r->state >> 32);
}
