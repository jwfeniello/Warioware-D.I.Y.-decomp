/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateSongBass ov018_021f9ee0_usa_cache_types
#define FillChordRootRhythmTrack target_021f9f20
/* NAMES END */
#include "wwdiy/music_editor.h"

extern void FillChordRootRhythmTrack(SongGeneratorPanel *, signed char *);

/* Song generator: fills the bass (melodic track 1) of each pattern with
 * FillChordRootRhythmTrack, four chords per pattern. */
void GenerateSongBass(SongGeneratorPanel *panel, MusicPattern *patterns)
{
  int i;
  for (i = 0; i < panel->chordCount / 4; i++)
  {
    FillChordRootRhythmTrack(panel, patterns[i].notes[1]);
  }
}
