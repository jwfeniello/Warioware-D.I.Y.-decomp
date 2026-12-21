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
