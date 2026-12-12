/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;

extern int target_0205e1f0();

int  main_0205d470_usa_typed(int a1, int a2, int a3, int a4)
{
  if ( (*(u32 *)0x21ccaf4u) != 1 )
    return 2;
  if ( a1 != 0 )
    return target_0205e1f0((int **)a1, a2, a3, a4);
  return 2;
}

