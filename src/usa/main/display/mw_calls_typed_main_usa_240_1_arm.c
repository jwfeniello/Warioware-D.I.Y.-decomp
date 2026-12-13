/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapPointerVectors main_0201147c_usa_typed
#define SwapWords_02001c0c target_02001c0c
#define SwapWords_02001c20 target_02001c20
/* NAMES END */
typedef unsigned int u32;

extern void SwapWords_02001c0c();
extern void SwapWords_02001c20();

void  SwapPointerVectors(int *a1, unsigned int *a2)
{
  SwapWords_02001c0c((unsigned int *)a1 + 2, a2 + 2);
  SwapWords_02001c20((void **)a1, (void **)a2);
  SwapWords_02001c0c((unsigned int *)a1 + 1, a2 + 1);
}

