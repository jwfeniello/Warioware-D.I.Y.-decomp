/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScratchRecordDjDisc ov027_021e0858_usa_UpdateTouchDialAngle
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define FX_Atan2Idx target_0208fa18
#define ConvertDiscAngleToTime target_021e1174
/* NAMES END */
#include "wwdiy/record_dj.h"
typedef unsigned short u16;
extern "C" {
extern u8 gTouchInput[];
u16 *GetTouchPosition(u8 *);
u16 FX_Atan2Idx(int, int);
int ConvertDiscAngleToTime(RecordDj *, int);
}

/* Step callback of the disc while it is scratched (RECORD_DJ_CB_DRAG_DISC):
 * the stylus's angle around the disc's centre against the disc's own
 * rotation (a quarter turn back) gives the angle to turn the disc by,
 * -0x8000..0x8000, and backwards at most by the rotation (the start of
 * the pattern). scratchTime gets it as playback time, which
 * UpdatePatternPlaybackPosition applies. */
extern "C" void ScratchRecordDjDisc(RecordDj *dj) {
  int angle;
  int x = GetTouchPosition(gTouchInput)[0];
  int y = GetTouchPosition(gTouchInput)[1];
  angle = FX_Atan2Idx(y - RECORD_DJ_DISC_Y, x - RECORD_DJ_DISC_X);
  u16 base = dj->controls[RECORD_DJ_DISC].rotation;
  unsigned current =
      base >= 0x4000 ? (u16)(base - 0x4000) : (u16)(base + 0xc000);
  int delta = angle - current;
  if (delta > 32768)
    delta -= 65536;
  if (delta < -32768)
    delta += 65536;
  if (delta < -base)
    delta = -base;
  dj->scratchTime = ConvertDiscAngleToTime(dj, delta);
  dj->touchAngle = angle;
}
