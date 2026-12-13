/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateSongMelody ov018_021f9cf4_usa_cache_types
#define GenerateMelodyPhraseNotes target_021f9d40
/* NAMES END */
#include "wwdiy/music_editor.h"

extern void GenerateMelodyPhraseNotes(SongGeneratorPanel *, MusicPattern *, int);

/* Song generator: resets lowestNote / highestNote (which
 * GenerateMelodyPhraseNotes lowers / raises) to 24 and 0, then generates
 * the melody of each pattern, four chords per pattern. */
void GenerateSongMelody(SongGeneratorPanel *panel, MusicPattern *patterns)
{
  int i;
  panel->lowestNote = 24; /* lowest note so far: start at the top slot */
  panel->highestNote = 0;
  for (i = 0; i < panel->chordCount / 4; i++)
  {
    GenerateMelodyPhraseNotes(panel, &patterns[i], i);
  }
}
