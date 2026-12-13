/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySoundPattern ov018_021f719c_usa_CopySoundPattern
/* NAMES END */

#include "wwdiy/music_editor.h"

/* The retail code copies these bytes as unsigned char on both sides. The
 * signed char members compile to signed loads, a (u8) cast of the value
 * does not change that, and converting only the source assigns the
 * registers differently. */
#define BYTE(member) (*(unsigned char *)&(member))

/* Copies pattern `source` to `dest`: notes, drums, volume, pan,
 * instruments and drum kit (instrument[MUSIC_RHYTHM_TRACK] is drum_kit)
 * and extra[1]; the other extra bytes are not copied. `scene` is not
 * used. */
extern "C" void CopySoundPattern(ArrangementScene *scene, MusicPattern *source,
                                 MusicPattern *dest) {
  for (int step = 0; step < MUSIC_STEPS; ++step) {
    for (int track = 0; track < MUSIC_MELODIC_TRACKS; ++track)
      dest->notes[track][step] = source->notes[track][step];
    for (int row = 0; row < MUSIC_DRUM_ROWS; ++row)
      dest->drums[row][step] = source->drums[row][step];
  }
  for (int track = 0; track < MUSIC_TRACKS; ++track) {
    BYTE(dest->volume[track]) = BYTE(source->volume[track]);
    BYTE(dest->pan[track]) = BYTE(source->pan[track]);
    BYTE(dest->instrument[track]) = BYTE(source->instrument[track]);
  }
  dest->extra[1] = BYTE(source->extra[1]);
}
