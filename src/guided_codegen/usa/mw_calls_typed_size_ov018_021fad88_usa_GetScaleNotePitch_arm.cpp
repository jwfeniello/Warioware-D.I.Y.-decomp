/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScaleNotePitch ov018_021fad88_usa_GetScaleNotePitch
#define GetScaleDegreeForPitch target_021fadf0
/* NAMES END */
typedef signed char s8;
#include "wwdiy/music_editor.h"
extern "C" {
/* Semitones of the 7 scale degrees, one scale per style; -1 marks a
 * degree the style does not use (ChooseGeneratorChordTone). */
extern const s8 target_02200504[][7];
int GetScaleDegreeForPitch(SongGeneratorPanel *, int);
}

/* Returns the note `steps` scale degrees above note `note` in the style's
 * scale, counted from the key's root (the first note of the style's first
 * chord); 1 is the note's own degree. */
extern "C" int GetScaleNotePitch(SongGeneratorPanel *panel, int note, int steps) {
  int degree = GetScaleDegreeForPitch(panel, note);
  int total = degree + steps;
  int root = panel->chordTable[0].notes[0];
  const s8 *scale = target_02200504[panel->style];
  degree = total - 2;
  int offset = 0;
  while (degree >= 7) {
    degree -= 7;
    offset += 12;
  }
  return (s8)(offset + (root + scale[degree]));
}
