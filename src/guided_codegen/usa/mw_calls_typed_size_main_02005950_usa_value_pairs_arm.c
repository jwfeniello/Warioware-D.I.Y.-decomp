/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTouchHistoryEntry main_02005950_usa_value_pairs
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned char u8;

/* The sample returned for a time before a recorded sequence starts
 * (words 0 and 0x30000). */
extern u8 target_020b7500[];

/* Returns the touch sample from `age` frames ago: during a playback the
 * recorded sample (the empty one at data_020b7500 before its start),
 * otherwise the sample in the history ring. */
unsigned short * GetTouchHistoryEntry(TouchInput *touch, int age)
{
  int samples;
  int position;
  int i;

  if ( touch->playing == 1 && (samples = (int)touch->playback) != 0 )
  {
    position = touch->playbackPosition - age;
    if (position >= 0) return (unsigned short *)(samples + sizeof(TouchSample) * position);
    return (unsigned short *)target_020b7500;
  }
  else
  {
    for ( i = touch->newest - age; i < 0; i += TOUCH_HISTORY )
      ;
    while ( i >= TOUCH_HISTORY )
      i -= TOUCH_HISTORY;
    return &touch->history[i].x;
  }
}
