/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;

extern int target_0206ca40();
extern int target_0206dfc4();
extern int target_0206e0b8();
extern void target_0206b974();

int  main_0206e100_usa_typed(void *a1, int a2, int a3)
{
  int v7; 

  if ( target_0206dfc4(a1, 0, a3 + 7, &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, (int *)a2, a3);
  return target_0206e0b8(a1) != 0;
}

int  main_0206e358_usa_typed(void *a1, int *a2, int a3)
{
  int v7; 

  if ( target_0206dfc4(a1, 5u, a3 + 7 + *(u32 *)(*((u32 *)a1 + 2) + 68), &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, a2, a3);
  return target_0206e0b8(a1) != 0;
}

void  main_0206cad4_usa_typed(void *a1)
{
  target_0206ca40(a1, 7, 2);
}

int  main_0206e1dc_usa_typed(void *a1, int *a2, int *a3)
{
  int v7; 

  if ( target_0206dfc4(a1, 2u, *(u32 *)(*((u32 *)a1 + 2) + 68) + 71, &v7) == 0 )
    return 0;
  if ( v7 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, a2, 32);
  target_0206b974((char *)a1 + 80, a3, 32);
  if ( target_0206e0b8(a1) == 0 )
    return 0;
  *((u32 *)a1 + 35) = *((u32 *)a1 + 34);
  return 1;
}

int  main_0206e174_usa_typed(void *a1, int a2)
{
  int v5; 

  if ( target_0206dfc4(a1, 1u, *(u32 *)(*((u32 *)a1 + 2) + 68) + 39, &v5) == 0 )
    return 0;
  if ( v5 != 0 )
    return 1;
  target_0206b974((char *)a1 + 80, (int *)a2, 32);
  return target_0206e0b8(a1) != 0;
}

