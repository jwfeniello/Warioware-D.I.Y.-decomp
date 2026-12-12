/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseWeightedChord ov018_021faedc_usa_ChooseWeightedChord
#define gRandom target_01ffe200
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gRandom[]; /* random number state */
unsigned NextMicrogameRandomValue(void *);
}

/* Returns a random chord of the style's seven whose bit is in `allowed`
 * and not in `excluded`. Each such chord counts once, once more if its
 * bit is 1 or 16, and once more if it is in `preferred`. */
extern "C" GeneratorChord ChooseWeightedChord(SongGeneratorPanel *panel, int allowed,
                                              int preferred, u8 excluded) {
  int choices[28];
  int count = 0;
  for (int i = 0; i < 7; ++i) {
    if (!(excluded & panel->chordTable[i].bit) && (allowed & panel->chordTable[i].bit)) {
      choices[count++] = i;
      if (panel->chordTable[i].bit & 17)
        choices[count++] = i;
      if (preferred & panel->chordTable[i].bit)
        choices[count++] = i;
    }
  }
  int which = choices[NextMicrogameRandomValue(gRandom) % count];
  return panel->chordTable[which];
}
