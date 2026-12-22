typedef unsigned int u32;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_lib_nitro.h"


/* Style 5: copies preset accompaniment of rhythmPresets (drum kit, rhythm
 * volume and drum hits) into each generated pattern. */
void CopyPresetDrums(SongGeneratorPanel *panel, MusicPattern *patterns)
{
  int i;
  MusicPattern *pattern;

  for (i = 0; i < panel->chordCount / 4; i++) {
    pattern = &patterns[i];
    pattern->volume[MUSIC_RHYTHM_TRACK] = panel->rhythmPresets[panel->accompaniment].volume;
    pattern->drum_kit = panel->rhythmPresets[panel->accompaniment].drumKit;
    MI_CpuCopy8(panel->rhythmPresets[panel->accompaniment].drums, pattern->drums,
               sizeof(pattern->drums));
  }
}
