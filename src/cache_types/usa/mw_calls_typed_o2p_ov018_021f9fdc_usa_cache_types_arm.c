/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillPercussionRowsForTracks ov018_021f9fdc_usa_cache_types
#define FillSoundPercussionRows target_021fa018
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
#include "wwdiy/music.h"

extern void FillSoundPercussionRows();

/* Music generator: runs FillSoundPercussionRows on each of the first
 * (chord count at 0x350F / 4) patterns. */
void FillPercussionRowsForTracks(undefined *generator, MusicPattern *patterns)
{
  int i;
  /* The unsigned shift is needed to match (lsr, not asr). */
  for (i = 0; i < (int)((u32)generator[0x350f] >> 2); i++)
  {
    FillSoundPercussionRows(generator, &patterns[i]);
  }
}
