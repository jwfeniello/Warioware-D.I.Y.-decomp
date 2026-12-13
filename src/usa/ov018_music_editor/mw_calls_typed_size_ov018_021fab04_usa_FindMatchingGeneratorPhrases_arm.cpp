/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindMatchingGeneratorPhrases ov018_021fab04_usa_FindMatchingGeneratorPhrases
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

/* Stores in `out` (at most `capacity`) the indexes of the phrases of
 * phraseTable that start on the scale degree of `degree` (mod 7), have at
 * most `limit` notes and carry all the flags in `flag` plus the flag of
 * chord bit `chordBit` (1 -> 8, 2 -> 16, 4 or 32 -> 32, 8 -> 64, 16 or
 * 64 -> 128). Returns how many were stored. */
extern "C" int FindMatchingGeneratorPhrases(
    SongGeneratorPanel *panel, int *out, int capacity, int chordBit, unsigned limit, s8 degree,
    u8 flag) {
  u8 flags = flag;
  switch (chordBit) {
  case 32:
    flags |= 32;
    break;
  case 64:
    flags |= 128;
    break;
  case 1:
    flags |= 8;
    break;
  case 2:
    flags |= 16;
    break;
  case 4:
    flags |= 32;
    break;
  case 8:
    flags |= 64;
    break;
  case 16:
    flags |= 128;
    break;
  }
  int count = 0, i = 0;
  int start = degree % 7;
  GeneratorPhrase *p;
  for (; panel->phraseTable[i].count && count < capacity; ++i) {
    p = &panel->phraseTable[i];
    if (p->degrees[0] % 7 == start && panel->phraseTable[i].count <= limit &&
        flags == (flags & p->flags))
      out[count++] = i;
  }
  return count;
}
