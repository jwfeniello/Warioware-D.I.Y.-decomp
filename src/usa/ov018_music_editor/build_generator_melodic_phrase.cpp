#include "wwdiy/music_editor.h"
#include "wwdiy/decls/itcm.h"
typedef unsigned char u8;
typedef signed char s8;

extern "C" {
/* Semitones of the 7 scale degrees per style; -1 for a degree not used. */
extern const s8 target_02200504[][7];
extern u8 gRandom[];
s8 ChooseGeneratorChordTone(SongGeneratorPanel *, GeneratorChord chord, s8 previous, int skipFourth);
u8 GetScaleDegreeForPitch(SongGeneratorPanel *, s8 pitch);
s8 GetScaleNotePitch(SongGeneratorPanel *, s8 note, int steps);
s8 FitPitchToEditorRange(SongGeneratorPanel *, s8 pitch, s8 base, int range);
s8 ComputeOctaveShiftTowardPitch(SongGeneratorPanel *, int pitch, int base, int range);
int FindMatchingGeneratorPhrases(SongGeneratorPanel *, int *out, int capacity, u8 chordBit,
                                 unsigned limit, s8 degree, int flag);
}

#define MAX_CANDIDATES 128
#define PHRASE_REPEATS_NOTE 0x20 /* kind: not used right after a repeated note */
#define LAST_POSITION 4          /* the end of the melody: phrases ending on the key note count twice */

/* Writes a melody of `length` notes for one chord into panel->phraseNotes: the
 * first is a tone of the chord near `previous` (-1 for none), the others are phrases
 * of phraseTable that start on the scale degree of the last note. A phrase counts when
 * all of its notes are in slots 0-24, within 17 of the highest and lowest note so far
 * and on degrees the style uses. When none fits, the last note is repeated. In the
 * styles 2-4 the phrases move with the key, in the others with the chord.
 * Always returns 0. The compiler only makes the retail code when the result is a
 * variable set on some paths; which paths is not known (several give the same bytes). */
extern "C" int BuildGeneratorMelodicPhrase(SongGeneratorPanel *panel, GeneratorChord chord,
                                           unsigned length, s8 previous, s8 position) {
  int total;
  int result;
  int melodic = 0;
  switch (panel->style) {
  case 2:
  case 3:
  case 4:
    melodic = 1;
  }
  s8 base = chord.notes[0];
  s8 adjust = 0; /* the octave shift of the first note; later the last note */
  s8 first = ChooseGeneratorChordTone(panel, chord, previous,
                                       (position == LAST_POSITION || length == 1) ? 1 : 0);
  if (!melodic)
    first = GetScaleNotePitch(panel, first, 1);
  if (previous != -1) {
    for (int range = 4; range < 12; range += 2) {
      adjust = FitPitchToEditorRange(panel, previous, first, range);
      if (adjust != -1)
        break;
    }
  }
  panel->phraseNotes[0] = first + adjust;
  panel->phraseNoteCount = 1;
  bool repeated = previous == panel->phraseNotes[0];
  u8 scale = 1;
  if (melodic)
    base = panel->chordTable[0].notes[0];
  else
    scale = GetScaleDegreeForPitch(panel, chord.notes[0]);

  while (panel->phraseNoteCount < length) {
    int candidates[MAX_CANDIDATES];
    int chosen[MAX_CANDIDATES];
    adjust = panel->phraseNotes[panel->phraseNoteCount - 1];
    int degree = (GetScaleDegreeForPitch(panel, adjust) + 7 - scale) % 7 + 1;
    u8 remaining = length - (panel->phraseNoteCount - 1);
    total = FindMatchingGeneratorPhrases(panel, candidates, MAX_CANDIDATES, chord.bit, remaining,
                                         degree, position);
    s8 shift = ComputeOctaveShiftTowardPitch(panel, adjust, GetScaleNotePitch(panel, base, degree), 11);
    int found = 0;
    for (int i = 0; i < total; i++) {
      int index = candidates[i];
      if (repeated && panel->phraseTable[index].kind == PHRASE_REPEATS_NOTE)
        continue;
      int octave = (panel->phraseTable[index].degrees[0] - 1) / 7 * -12;
      bool invalid = false;
      bool ends = false;
      for (int j = 1; j < panel->phraseTable[index].count; j++) {
        int note = octave + (shift + GetScaleNotePitch(panel, base, panel->phraseTable[index].degrees[j]));
        u8 step = (GetScaleDegreeForPitch(panel, note) - 1) % 7;
        if (note < 0 || note > MUSIC_NOTE_SLOTS - 1 || note < panel->highestNote - 17 ||
            note > panel->lowestNote + 17 || target_02200504[panel->style][step] == -1) {
          invalid = 1;
          break;
        }
        if (j == panel->phraseTable[index].count - 1 && remaining == panel->phraseTable[index].count &&
            note % 12 == chord.notes[0] % 12)
          ends = 1;
      }
      if (!invalid) {
        chosen[found++] = index;
        if (ends && position == LAST_POSITION)
          chosen[found++] = index;
      }
    }
    if (found != 0) {
      result = 0;
      int index = chosen[NextMicrogameRandomValue(gRandom) % found];
      int octave = (panel->phraseTable[index].degrees[0] - 1) / 7 * -12;
      for (int j = 1; j < panel->phraseTable[index].count; j++) {
        panel->phraseNotes[panel->phraseNoteCount++] =
            octave + (shift + GetScaleNotePitch(panel, base, panel->phraseTable[index].degrees[j]));
      }
      repeated = 0;
      if (panel->phraseNoteCount >= 2 &&
          panel->phraseNotes[panel->phraseNoteCount - 1] == panel->phraseNotes[panel->phraseNoteCount - 2])
        repeated = 1;
    } else {
      while (panel->phraseNoteCount < length) {
        panel->phraseNotes[panel->phraseNoteCount] = panel->phraseNotes[panel->phraseNoteCount - 1];
        panel->phraseNoteCount++;
      }
    }
  }
  return result;
}
