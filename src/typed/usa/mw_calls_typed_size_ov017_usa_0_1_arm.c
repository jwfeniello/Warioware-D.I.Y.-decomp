/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WrapValueToRange ov017_021e98b0_usa_typed
/* NAMES END */
typedef unsigned int u32;

void  WrapValueToRange(int *a1, int a2, int a3)
{
  int v3; 

  v3 = a3 - a2 + 1;
  while ( *a1 > a3 )
    *a1 -= v3;
  while ( *a1 < a2 )
    *a1 += v3;
}

