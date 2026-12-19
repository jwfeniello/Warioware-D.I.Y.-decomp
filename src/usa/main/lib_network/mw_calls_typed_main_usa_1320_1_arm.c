/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiInitialize target_0205e1f0
/* NAMES END */
typedef unsigned int u32;

extern int gpiInitialize();

int  main_0205d470_usa_typed(int a1, int a2, int a3, int a4)
{
  if ( (*(u32 *)0x21ccaf4u) != 1 )
    return 2;
  if ( a1 != 0 )
    return gpiInitialize((int **)a1, a2, a3, a4);
  return 2;
}

