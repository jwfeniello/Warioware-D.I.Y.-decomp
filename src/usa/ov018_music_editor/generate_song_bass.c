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
