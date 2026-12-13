/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseGeneratorChordTone ov018_021faf94_usa_ChooseGeneratorChordTone
#define gRandom target_01ffe200
#define NextMicrogameRandomValue target_01ff8024
#define GetScaleDegreeForPitch target_021fadf0
#define GetScaleNotePitch target_021fad88
#define FitPitchToEditorRange target_021facec
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
/* Semitones of the 7 scale degrees per style; -1 for a degree not used. */
extern const s8 target_02200504[][7];
extern u8 gRandom[]; /* random number state */
unsigned NextMicrogameRandomValue(void *);
int GetScaleDegreeForPitch(SongGeneratorPanel *, int);
s8 GetScaleNotePitch(SongGeneratorPanel *, int, int),
    FitPitchToEditorRange(SongGeneratorPanel *, int, int, int);
}

/* Returns a random note of `chord` to start a phrase with: notes on a
 * scale degree the style does not use are skipped, and so is the fourth
 * note when `skipFourth` is set. Without a previous note the root is
 * taken at once; otherwise each note that can be moved within a range of
 * `previous` (4, widened by 2 up to 12 until one fits) counts once, twice
 * if it differs from `previous`. Falls back to the root. */
extern "C" int ChooseGeneratorChordTone(SongGeneratorPanel *panel, GeneratorChord chord,
                                        int previous, int skipFourth) {
  int range = 4, count = 0, picks[10];
  while (!count) {
    for (int i = 0; i < 5; ++i) {
      int note = chord.notes[i];
      if (note == -1 || (i == 3 && skipFourth))
        continue;
      int pitch = GetScaleNotePitch(panel, note, 1);
      u8 degree = (GetScaleDegreeForPitch(panel, pitch) - 1) % 7;
      if (target_02200504[panel->style][degree] == -1)
        continue;
      if (!i && previous == -1)
        return chord.notes[0];
      s8 offset = 0;
      if (previous != -1)
        offset = FitPitchToEditorRange(panel, previous, pitch, range);
      if (offset != -1) {
        picks[count++] = i;
        if (previous - (pitch + offset))
          picks[count++] = i;
      }
    }
    if (!count) {
      if (range >= 11)
        break;
      range += 2;
    }
  }
  if (!count)
    return chord.notes[0];
  return chord.notes[picks[NextMicrogameRandomValue(gRandom) % count]];
}
