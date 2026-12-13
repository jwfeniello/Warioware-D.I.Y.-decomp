/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
/* NAMES END */
typedef unsigned int u32;

extern void gsifree();

int  main_02058930_usa_typed(void *a1, int a2)
{
  if ( a2 != 0 )
  {
    if ( *(u32 *)a2 != 0 )
    {
      gsifree(*(void **)a2);
      *(u32 *)a2 = 0;
    }
    *(u32 *)(a2 + 8) = 0;
    *(u32 *)(a2 + 12) = 0;
  }
  return 1;
}

