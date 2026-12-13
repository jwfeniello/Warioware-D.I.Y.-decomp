/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScaleDegreeForPitch ov018_021fadf0_usa_GetScaleDegreeForPitch
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
/* Semitones of the 7 scale degrees, one scale per style. */
extern "C" s8 target_02200504[][7];

/* Returns the scale degree (1-7) of note `pitch` in the style's scale,
 * counted from the key's root: the degree whose semitone it is, else 7 or
 * 6 when it is just above the 7th or 6th, else the first degree at or
 * above it. Tries the altScale scale after the style's own; returns 0 if
 * neither gives a degree. */
extern "C" int GetScaleDegreeForPitch(SongGeneratorPanel *panel, int pitch) {
  s8 *scale = target_02200504[panel->style];
  int rel = pitch - panel->chordTable[0].notes[0];
  for (;;) {
    int note = rel;
    while (note >= 12)
      note -= 12;
    while (note < 0)
      note += 12;
    for (int i = 0; i < 7; i++)
      if (note == scale[i])
        return (u8)(i + 1);
    if (note - 1 == scale[6])
      return 7;
    if (note - 1 == scale[5])
      return 6;
    for (int i = 0; i < 7; i++)
      if (note <= scale[i])
        return (u8)(i + 1);
    s8 *next = target_02200504[panel->altScale];
    if (scale != next) {
      scale = next;
      continue;
    }
    return 0;
  }
}
