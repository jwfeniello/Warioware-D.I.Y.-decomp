/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvertDiscAngleToTime ov027_021e1174_usa_global_field
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/record_dj.h"

extern int _s32_div_f();

/* Turns an angle the disc was turned by (0x10000 a turn) into playback
 * time: a turn is one pattern (32 steps of MUSIC_STEP_TIME, 2048 angle
 * units a step) at 120 BPM, scaled by 120 / the record's BPM. */
int ConvertDiscAngleToTime(RecordDj *dj, int angle)
{
  return RECORD_DEFAULT_BPM * _s32_div_f(MUSIC_STEP_TIME * angle / 2048,
                                         MUSIC_TEMPO_BPM(RECORD_DJ_UBYTE(RECORD_DJ_RECORD->song.tempo)));
}
