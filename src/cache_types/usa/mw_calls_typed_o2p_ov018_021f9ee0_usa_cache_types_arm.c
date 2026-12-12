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

extern void FillChordRootRhythmTrack();

void ProcessGeneratedSongTracks(undefined *arg0, int arg1)
{
  int iVar1;
  for (iVar1 = 0; iVar1 < ((int) ((uint) (((unsigned int)((byte) arg0[0x350f])) >> 2))); iVar1 = iVar1 + 1)
  {
    FillChordRootRhythmTrack(arg0, ((iVar1 * 0x114) + arg1) + 0x20);
  }

  return;
}
