/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeThreadLocked target_020934dc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int target_0207b504();
extern int target_0207b9d0();
extern int target_0207cbe0();
extern int target_0207cce4();
extern int WakeThreadLocked();
extern int target_02093548();

int  main_0207cd6c_usa_typed(int a1, int a2)
{
  return target_0207cce4(a1, 17, a2);
}

int  main_0207ccc8_usa_typed(int a1)
{
  int v1; 

  v1 = target_0207b504(a1);
  if ( v1 != 0 )
    return target_0207b9d0(v1);
  else
    return 1;
}

int  main_0207d5e4_usa_typed(int a1, int a2)
{
  int result; 
  int v3; 

  result = target_0207cbe0(a1, a2);
  v3 = result;
  if ( result != 0 )
  {
    target_02093548();
    *(u8 *)(v3 + 8) = 0;
    result = *(u32 *)(v3 + 4) - 1;
    if ( (unsigned int)result <= 1 )
    {
      *(u32 *)(v3 + 4) = 0;
      return WakeThreadLocked(*(u32 *)v3);
    }
  }
  return result;
}

int  main_0207cd58_usa_typed(int a1, int a2)
{
  return target_0207cce4(a1, 16, a2);
}

