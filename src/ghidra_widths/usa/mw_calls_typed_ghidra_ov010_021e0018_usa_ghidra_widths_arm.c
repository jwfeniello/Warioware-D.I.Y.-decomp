/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMedalRewarded ov010_021e0018_usa_ghidra_widths
/* NAMES END */
#include "wwdiy/diy_data.h"

extern unsigned char gMedalStates[];

/* Returns 1 when medal `medal` is MEDAL_REWARDED_NEW or MEDAL_REWARDED:
 * the details then show its reward icon. */
int IsMedalRewarded(DiyData *data,int medal)

{
  if (*(unsigned char *)(medal + ((unsigned int)gMedalStates)) == MEDAL_REWARDED_NEW) {
    return 1;
  }
  return (unsigned int)(*(unsigned char *)(medal + ((unsigned int)gMedalStates)) == MEDAL_REWARDED);
}
