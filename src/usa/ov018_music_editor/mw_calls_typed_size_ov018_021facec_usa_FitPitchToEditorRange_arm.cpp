/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FitPitchToEditorRange ov018_021facec_usa_FitPitchToEditorRange
#define ComputeOctaveShiftTowardPitch target_021fac44
/* NAMES END */
typedef signed char s8;
#include "wwdiy/music_editor.h"
extern "C" s8 ComputeOctaveShiftTowardPitch(SongGeneratorPanel *, int, int, int);

/* Returns the octave shift for note `base` that puts it within `range`
 * of `pitch` (ComputeOctaveShiftTowardPitch), moved an octave when the
 * result would leave the band from highestNote - 17 to lowestNote + 17.
 * Returns -1 when no such shift keeps the note within range, inside
 * slots 0-24 and inside that band. */
extern "C" int FitPitchToEditorRange(SongGeneratorPanel *panel, int pitch, int base, int range) {
  s8 shift = ComputeOctaveShiftTowardPitch(panel, pitch, base, range);
  int lo = panel->highestNote - 17;
  if (base + shift < lo)
    shift = (s8)(shift + 12);
  int hi = panel->lowestNote + 17;
  if (base + shift > hi)
    shift = (s8)(shift - 12);
  int note = base + shift;
  int diff = pitch - note;
  if (diff > range || diff < -range)
    return -1;
  if (note > MUSIC_NOTE_SLOTS - 1 || note > hi)
    return -1;
  if (note < 0 || note < lo)
    return -1;
  return shift;
}
