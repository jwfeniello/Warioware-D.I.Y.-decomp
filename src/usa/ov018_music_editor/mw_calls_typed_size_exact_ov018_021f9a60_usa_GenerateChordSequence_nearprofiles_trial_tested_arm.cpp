/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateChordSequence_021f9a60 ov018_021f9a60_usa_GenerateChordSequence_v0
#define ChooseWeightedChord target_021faedc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* The five note slots of a chord, copied as one object. */
struct ChordNotes {
  u8 n[5];
};
/* ChooseWeightedChord returns a GeneratorChord; declared here with the
 * hidden result pointer first, as it is called. */
extern "C" void ChooseWeightedChord(GeneratorChord *result, SongGeneratorPanel *panel,
                                    u8 allowed, u8 preferred, u8 excluded);

/* Groups of chords by GeneratorChord.bit; probably the tonic (I, iii, vi),
 * subdominant (ii, IV) and dominant (V, vii) chords of the style's
 * seven. */
#define CHORDS_TONIC 0x25
#define CHORDS_SUBDOMINANT 0x0A
#define CHORDS_DOMINANT 0x50
#define CHORDS_ALL 0x7F

/* Fills panel->chords with chordCount chords (ChooseWeightedChord). The
 * style sets the first allowed, preferred and excluded chords. After a
 * tonic chord any chord may follow, after a subdominant the same chord or
 * a dominant, after a dominant the same chord or a tonic; two chords of a
 * group in a row lead on to the next group. Without altScale the
 * second-to-last chord may not be bit 1; with it, chord bit 64 allows only
 * bits 0 and 6 next. Style 3 always allows bits 0-1, style 2 prefers the
 * chord just chosen. */
extern "C" void GenerateChordSequence_021f9a60(SongGeneratorPanel *panel) {
  u8 allowed = CHORDS_TONIC, preferred = 0, excluded = 0;
  switch (panel->style) {
  case 0:
    allowed |= CHORDS_SUBDOMINANT;
    preferred |= 27;
    excluded = 64;
    break;
  case 1:
    allowed |= CHORDS_SUBDOMINANT;
    preferred = 27;
    excluded = 4;
    break;
  case 2:
    preferred |= 25;
    excluded = 102;
    break;
  case 3:
    excluded = 124;
    break;
  case 4:
    allowed |= CHORDS_SUBDOMINANT;
    excluded = 100;
    break;
  case 5:
    allowed |= CHORDS_SUBDOMINANT;
    preferred |= 27;
    excluded = 64;
    break;
  }
  for (int i = 0; i < panel->chordCount; ++i) {
    GeneratorChord chord;
    ChooseWeightedChord(&chord, panel, allowed, preferred, excluded);
    /* chords[i] written through a byte pointer; the member form compiles
     * differently. */
    u8 *b = (u8 *)panel + i * 7;
    GeneratorChord *p = (GeneratorChord *)(b + 0x351c);
    b[0x351c] = chord.bit;
    b[0x351d] = chord.kind;
    *(ChordNotes *)(b + 0x351e) = *(ChordNotes *)chord.notes;
    u8 key = p->bit;
    if (key & CHORDS_TONIC) {
      if (i > 0 && (p[-1].bit & CHORDS_TONIC))
        allowed = CHORDS_SUBDOMINANT;
      else
        allowed = CHORDS_ALL;
    } else if (key & CHORDS_SUBDOMINANT) {
      if (i > 0 && (p[-1].bit & CHORDS_SUBDOMINANT))
        allowed = CHORDS_DOMINANT;
      else
        allowed = key | CHORDS_DOMINANT;
    } else if (key & CHORDS_DOMINANT) {
      if (i > 0 && (p[-1].bit & CHORDS_DOMINANT))
        allowed = CHORDS_TONIC;
      else
        allowed = key | CHORDS_TONIC;
    }
    if (!panel->altScale) {
      if (i == panel->chordCount - 2)
        allowed &= 125;
    } else if (key == 64)
      allowed &= 65;
    switch (panel->style) {
    case 3:
      allowed = 3;
      break;
    case 2:
      if (i)
        allowed |= key;
      else
        allowed = key;
      preferred = key;
      break;
    }
  }
}
