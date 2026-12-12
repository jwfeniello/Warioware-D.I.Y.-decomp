/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreAllSoundPatternsActive ov013_021e2044_usa_typed_bounded
#define IsSoundPatternInactive_021dff98 target_021dff98
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int IsSoundPatternInactive_021dff98();
extern u8 gSaveManagerHigh[];

int  AreAllSoundPatternsActive()
{
  int i; 

  for ( i = 0; i < 24; ++i )
  {
    if ( IsSoundPatternInactive_021dff98((void *)((*(u32 *)(gSaveManagerHigh + 0xb2c)) + 256), i) != 0 )
      return 0;
  }
  return 1;
}

