/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkAllMedalsMessageShown ov010_021df928_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/diy_data.h"

/* SaveRecord.flags, declared as bytes and written through a cast: an
 * unsigned int variable compiles with other registers. */
extern unsigned char gSaveFlags[];
extern unsigned char gSaveManagerHigh[];
/* SaveManagerHigh.dirty (wwdiy/save.h) as an offset. */
#define DIY_DATA_SAVE_DIRTY 0xb08

/* Runs when the "You've earned all the medals!" window closes
 * (DIY_DATA_HANDLER_ALL_MEDALS_SHOWN): sets DIY_DATA_SAVE_FLAG_ALL_MEDALS
 * in SaveRecord.flags, so the message is shown once, and marks the save
 * dirty. */
void  MarkAllMedalsMessageShown()
{
  (*(unsigned int *)gSaveFlags) |= DIY_DATA_SAVE_FLAG_ALL_MEDALS;
  gSaveManagerHigh[DIY_DATA_SAVE_DIRTY] = 1;
}
