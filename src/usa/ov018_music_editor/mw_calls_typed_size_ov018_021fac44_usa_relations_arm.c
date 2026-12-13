/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeOctaveShiftTowardPitch ov018_021fac44_usa_relations
/* NAMES END */
#include "wwdiy/music_editor.h"

/* Returns the octave shift (a multiple of 12) that brings note `base`
 * within `range` of `pitch` and keeps it inside slots 0-24, or 0 if either
 * note is outside 0-24. The shift is kept as a signed byte. */
int ComputeOctaveShiftTowardPitch(SongGeneratorPanel *panel, int pitch, int base, int range)

{
  int shift;

  if (pitch < 0 || pitch > MUSIC_NOTE_SLOTS - 1 || base < 0 || base > MUSIC_NOTE_SLOTS - 1) {
    return 0;
  }
  shift = 0;
  while (pitch - (base + shift) > range) {
    shift = (signed char)(shift + 12);
  }
  while (pitch - (base + shift) < -range) {
    shift = (signed char)(shift - 12);
  }
  while (base + shift < 0) {
    shift = (signed char)(shift + 12);
  }
  while (base + shift > MUSIC_NOTE_SLOTS - 1) {
    shift = (signed char)(shift - 12);
  }
  return shift;
}
