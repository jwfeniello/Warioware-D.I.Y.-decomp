/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PM_GetBackLight main_0209bc84_usa_loadtypes
#define RunWithHandlerAndGetResult target_0209b9ac
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

extern int RunWithHandlerAndGetResult();

int  PM_GetBackLight(int a1, int a2)
{
  int result; 
  u16 v5; 

  result = RunWithHandlerAndGetResult(15, 1, (int)&v5);
  if ( result == 0 )
  {
    if ( a1 != 0 )
      *(u32 *)a1 = (v5 & 8) != 0;
    if ( a2 != 0 )
      *(u32 *)a2 = (v5 & 4) != 0;
  }
  return result;
}

