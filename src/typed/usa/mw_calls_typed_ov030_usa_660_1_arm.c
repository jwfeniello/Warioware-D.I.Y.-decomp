/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;

extern int target_02247158();

void  ov030_02246454_usa_typed(void *a1, int a2, int a3, int a4)
{
  target_02247158(
    a1,
    a2,
    (char *)(*(u32 *)(*((u32 *)a1 + 12) + 24) + a3),
    *(u32 *)(*((u32 *)a1 + 12) + 12) - a3,
    a4);
}

int  ov030_02248fb0_usa_typed(int a1)
{
  return 4 * ((a1 + 2) / 3);
}

