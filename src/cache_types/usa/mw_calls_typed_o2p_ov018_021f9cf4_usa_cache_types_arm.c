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

extern void GenerateMelodyPhraseNotes();

void GenerateArrangementBars(undefined *arg0, int arg1)
{
  int arg2;
  arg0[0x351a] = 0x18;
  arg0[0x351b] = 0;
  for (arg2 = 0; arg2 < ((int) ((uint) (((unsigned int)((byte) arg0[0x350f])) >> 2))); arg2 = arg2 + 1)
  {
    GenerateMelodyPhraseNotes(arg0, (arg2 * 0x114) + arg1, arg2);
  }

  return;
}
