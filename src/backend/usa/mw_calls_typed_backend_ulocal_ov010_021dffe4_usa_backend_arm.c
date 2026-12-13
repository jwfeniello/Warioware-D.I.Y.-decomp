/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMedalNew ov010_021dffe4_usa_backend
/* NAMES END */
#include "wwdiy/diy_data.h"

extern unsigned char gMedalStates[];

/* Returns 1 when medal `medal` is new (MEDAL_EARNED_NEW,
 * MEDAL_CHECKED_NEW or MEDAL_REWARDED_NEW): earned but not looked at. The
 * state is read as a plain char through the array's address, as in the
 * matched source. */
int IsMedalNew(DiyData *data,int medal)

{
  char state;

  state = *(char *)(medal + ((unsigned int)gMedalStates));
  if (state == MEDAL_EARNED_NEW) {
    return 1;
  }
  if (state == MEDAL_CHECKED_NEW) {
    return 1;
  }
  return (unsigned int)(state == MEDAL_REWARDED_NEW);
}
