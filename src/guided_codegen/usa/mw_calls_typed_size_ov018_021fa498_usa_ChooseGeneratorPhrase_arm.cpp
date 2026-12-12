/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseGeneratorRhythm ov018_021fa498_usa_ChooseGeneratorPhrase
#define gRandom target_01ffe200
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gRandom[]; /* random number state */
unsigned NextMicrogameRandomValue(void *);
}

/* GeneratorRhythm.flags bits of the styles. */
#define RHYTHM_STYLE_0_1 8
#define RHYTHM_STYLE_2 16
#define RHYTHM_STYLE_3 32
#define RHYTHM_STYLE_4 64
#define RHYTHM_LAST 8 /* GeneratorRhythm.levels bit for the last chord */

/* Picks a random rhythm (its index) from the melody table (kind 0) or the
 * bass table (kinds 1 and 2) that fits `levels` (phraseLevel; the last
 * chord, position 4, also accepts rhythms marked for the end) and has all
 * the flags of `position` and of the style. */
extern "C" int ChooseGeneratorRhythm(SongGeneratorPanel *panel, int kind, u8 levels, u8 position) {
  int options[64];
  unsigned i;
  i = position == 4 ? RHYTHM_LAST : 0;
  levels |= i;
  switch (panel->style) {
  default:
  case 0:
  case 1:
    position |= RHYTHM_STYLE_0_1;
    break;
  case 2:
    position |= RHYTHM_STYLE_2;
    break;
  case 3:
    position |= RHYTHM_STYLE_3;
    break;
  case 4:
    position |= RHYTHM_STYLE_4;
    break;
  }
  GeneratorRhythm *table = 0;
  int count = 0;
  switch (kind) {
  case 2:
    table = panel->bassRhythmTable;
    break;
  case 0:
    table = panel->melodyRhythmTable;
    break;
  case 1:
    table = panel->bassRhythmTable;
    break;
  }
  for (i = 0; table[i].count; ++i)
    if ((position & table[i].flags) == position && (levels & table[i].levels))
      options[count++] = i;
  return options[NextMicrogameRandomValue(gRandom) % count];
}
