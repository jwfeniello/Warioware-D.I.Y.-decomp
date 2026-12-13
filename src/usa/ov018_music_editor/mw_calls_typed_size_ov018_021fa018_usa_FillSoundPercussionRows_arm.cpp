/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillSoundPercussionRows ov018_021fa018_usa_FillSoundPercussionRows
/* NAMES END */
typedef signed char s8;
#include "wwdiy/music_editor.h"

/* Fills the drums of `pattern` from the accompaniment's drum pattern:
 * each drum row repeats its voice in all four 8-step parts, the drum on
 * the voice's steps and -1 on the others. */
extern "C" void FillSoundPercussionRows(SongGeneratorPanel *panel, MusicPattern *pattern) {
  for (int i = 0; i < MUSIC_DRUM_ROWS; i++) {
    GeneratorDrumVoice voice = panel->drumTable[panel->accompaniment].rows[i];
    for (int k = 0; k < 4; k++) {
      s8 *line = pattern->drums[i] + k * 8;
      int used = 0;
      for (int j = 0; j < 8; j++) {
        if (((voice.steps >> (7 - j)) & 1) && used < voice.count) {
          line[j] = voice.drum;
          used++;
        } else
          line[j] = -1;
      }
    }
  }
}
