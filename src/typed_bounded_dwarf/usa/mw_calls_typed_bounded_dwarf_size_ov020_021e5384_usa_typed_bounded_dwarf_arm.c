/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShuffleIndexes ov020_021e5384_usa_typed_bounded_dwarf
#define NextMicrogameRandomValue target_01ff8024
#define RuntimeU32Div target_020b4174
/* NAMES END */
#include "wwdiy/microgame_play.h"

extern int NextMicrogameRandomValue();
/* Unsigned division: the quotient in the low word, the remainder in the
 * high word. */
extern unsigned long long RuntimeU32Div();

/* Fills order[0..count-1] with 0..count-1 and shuffles it with random
 * (Fisher-Yates: each slot from the end swaps with a random one at or
 * before it). */
void ShuffleIndexes(RandomState *random, int *order, int count)
{
  int i;
  int j;
  unsigned int value;
  int other;
  int saved;

  for (i = 0; i < count; ++i)
    order[i] = i;
  for (j = count - 1; j > 0; --j)
  {
    value = NextMicrogameRandomValue(random);
    other = RuntimeU32Div(value, j + 1) >> 32;
    saved = order[j];
    order[j] = order[other];
    order[other] = saved;
  }
}
