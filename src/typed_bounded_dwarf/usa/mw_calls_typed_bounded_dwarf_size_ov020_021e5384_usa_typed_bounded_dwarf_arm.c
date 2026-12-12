/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShuffleIndexArray ov020_021e5384_usa_typed_bounded_dwarf
#define NextMicrogameRandomValue target_01ff8024
#define RuntimeU32Div target_020b4174
/* NAMES END */
typedef unsigned int u32;

extern int NextMicrogameRandomValue();
extern unsigned long long RuntimeU32Div();

void  ShuffleIndexArray(int *a1, void *a2, int a3)
{
  int i; 
  int j; 
  unsigned int v7; 
  int v8; 
  int v9; 

  for ( i = 0; i < a3; ++i )
    *((u32 *)a2 + i) = i;
  for ( j = a3 - 1; j > 0; --j )
  {
    v7 = NextMicrogameRandomValue(a1);
    v8 = RuntimeU32Div(v7, j + 1) >> 32;
    v9 = *((u32 *)a2 + j);
    *((u32 *)a2 + j) = *((u32 *)a2 + v8);
    *((u32 *)a2 + v8) = v9;
  }
}

