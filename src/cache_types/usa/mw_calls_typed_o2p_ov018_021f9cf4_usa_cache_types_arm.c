/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateArrangementBars ov018_021f9cf4_usa_cache_types
#define GenerateMelodyPhraseNotes target_021f9d40
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
#include "wwdiy/music.h"

extern void GenerateMelodyPhraseNotes();

/* Music generator: resets the lowest/highest generated note slot (bytes
 * 0x351A/0x351B, which GenerateMelodyPhraseNotes lowers/raises) to 24 and 0,
 * then generates melody notes for each pattern. Byte 0x350F is the chord
 * count (GenerateChordSequence), four chords per pattern. */
void GenerateArrangementBars(undefined *generator, MusicPattern *patterns)
{
  int i;
  generator[0x351a] = 24; /* lowest note so far: start at the top slot */
  generator[0x351b] = 0;  /* highest note so far */
  /* The unsigned shift is needed to match (lsr, not asr). */
  for (i = 0; i < (int)((u32)generator[0x350f] >> 2); i++)
  {
    GenerateMelodyPhraseNotes(generator, &patterns[i], i);
  }
}
