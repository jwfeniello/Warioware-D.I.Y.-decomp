/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessGeneratedSongTracks ov018_021f9ee0_usa_cache_types
#define FillChordRootRhythmTrack target_021f9f20
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
#include "wwdiy/music.h"

extern void FillChordRootRhythmTrack();

/* Music generator: fills melodic track 1 (notes[1]) of each of the first
 * (chord count at 0x350F / 4) patterns with FillChordRootRhythmTrack. */
void ProcessGeneratedSongTracks(undefined *generator, MusicPattern *patterns)
{
  int i;
  /* The unsigned shift is needed to match (lsr, not asr). */
  for (i = 0; i < (int)((u32)generator[0x350f] >> 2); i++)
  {
    FillChordRootRhythmTrack(generator, patterns[i].notes[1]);
  }
}
