/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendWmCommand11_0209f4a4 target_0209f4a4
/* NAMES END */
typedef unsigned int u32;

extern int SendWmCommand11_0209f4a4();

int  ov030_0220f738_usa_typed(int a1)
{
  int result; 

  if ( a1 == 0 )
    return -1;
  *(u32 *)((*(u32 *)0x2252734u) + 6800) = 2;
  result = SendWmCommand11_0209f4a4(a1);
  if ( result == 2 )
    return 0;
  return result;
}

