/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseGeneratedRhythmPatterns ov018_021f9c64_usa_ghidra
#define ChooseGeneratorRhythm target_021fa498
/* NAMES END */
#include "wwdiy/music_editor.h"

extern int ChooseGeneratorRhythm(SongGeneratorPanel *panel, int kind, int levels, int position);

/* Positions of a chord in the song, as GeneratorRhythm.flags bits. */
#define POSITION_FIRST 1
#define POSITION_MIDDLE 2
#define POSITION_LAST 4

/* Picks a melody rhythm for each chord (kind 0, by the chord's position
 * in the song) and one accompaniment rhythm (kind 1, any position), all
 * at phraseLevel. */
void ChooseGeneratedRhythmPatterns(SongGeneratorPanel *panel)

{
  int position;
  int i;

  for (i = 0; i < panel->chordCount; i++) {
    position = POSITION_MIDDLE;
    if (i == 0)
      position = POSITION_FIRST;
    else if (i == panel->chordCount - 1)
      position = POSITION_LAST;
    panel->melodyRhythms[i] = ChooseGeneratorRhythm(panel, 0, panel->phraseLevel, position);
  }
  panel->accompaniment = ChooseGeneratorRhythm(panel, 1, panel->phraseLevel, 0);
}
