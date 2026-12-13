/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransposeGeneratedNotes ov018_021fa330_usa_TransposeGeneratedNotes
/* NAMES END */
typedef signed char s8;
#include "wwdiy/music_editor.h"

/* Transposes the notes of one track (`notes`, 8 steps per chord) by
 * `amount`, raising notes below `low` by octaves. Unless the range is the
 * full 0-24, the track is then moved an octave down if all its notes are
 * at slot 14 or above, else each note is folded by octaves into
 * low..high. `max` is computed but not used. */
extern "C" void TransposeGeneratedNotes(SongGeneratorPanel *panel, s8 *notes, int amount, int low,
                                        int high) {
  int min = 24, max = 0; /* lowest / highest note after transposing */
  for (int chord = 0; chord < panel->chordCount; ++chord) {
    for (int i = 0; i < 8; ++i) {
      int step = i + chord * 8;
      s8 note = notes[step];
      if (note != -1) {
        note = (s8)(amount + note);
        while (note < low)
          note += 12;
        if (note < min)
          min = note;
        if (note > max)
          max = note;
        notes[step] = note;
      }
    }
  }
  if (low == 0 && high == 24)
    return;
  if (min >= 14) {
    for (int chord = 0; chord < panel->chordCount; ++chord) {
      for (int i = 0; i < 8; ++i) {
        int step = i + chord * 8;
        s8 note = notes[step];
        if (note != -1)
          notes[step] = note - 12;
      }
    }
    return;
  }
  for (int chord = 0; chord < panel->chordCount; ++chord) {
    for (int i = 0; i < 8; ++i) {
      int step = i + chord * 8;
      s8 note = notes[step];
      if (note != -1) {
        while (note < low)
          note += 12;
        while (note > high)
          note -= 12;
        notes[step] = note;
      }
    }
  }
}
