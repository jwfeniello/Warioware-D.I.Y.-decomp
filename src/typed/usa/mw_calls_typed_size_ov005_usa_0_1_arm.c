/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SplitNumberIntoDigits ov005_021de7d4_usa_typed
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;

extern int _s32_div_f();

void  SplitNumberIntoDigits(void *a1, unsigned int a2, unsigned int a3)
{
  unsigned int i; 
  unsigned int v7; 

  for ( i = 0; i < a2; ++i )
  {
    v7 = _s32_div_f(a3, 10);
    *((u32 *)a1 + i) = a3 - 10 * v7;
    a3 = v7;
  }
}

