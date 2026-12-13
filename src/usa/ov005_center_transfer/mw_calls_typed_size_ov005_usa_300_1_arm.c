/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitFourSlotsInvalid ov005_021efe84_usa_typed
/* NAMES END */
typedef unsigned int u32;

void  InitFourSlotsInvalid(int a1, int a2)
{
  unsigned int i; 

  for ( i = 0; i < 4; ++i )
    *(u32 *)(a2 + 4 * i) = -1;
}

