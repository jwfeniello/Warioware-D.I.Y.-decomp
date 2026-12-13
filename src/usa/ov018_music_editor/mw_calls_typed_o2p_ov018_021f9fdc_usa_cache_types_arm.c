/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateSongDrums ov018_021f9fdc_usa_cache_types
#define FillSoundPercussionRows target_021fa018
/* NAMES END */
#include "wwdiy/music_editor.h"

extern void FillSoundPercussionRows(SongGeneratorPanel *, MusicPattern *);

/* Song generator: fills the drums of each pattern with
 * FillSoundPercussionRows, four chords per pattern. */
void GenerateSongDrums(SongGeneratorPanel *panel, MusicPattern *patterns)
{
  int i;
  for (i = 0; i < panel->chordCount / 4; i++)
  {
    FillSoundPercussionRows(panel, &patterns[i]);
  }
}
