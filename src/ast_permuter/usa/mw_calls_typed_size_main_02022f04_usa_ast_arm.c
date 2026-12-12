/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferIdleState main_02022f04_usa_ast
#define GetLastConnectionState target_0202324c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 GetLastConnectionState(u8 *);

s32 IsTransferIdleState(u8 *arg0)
{
  if (((*((u8 *) (((u8 *) arg0) + 0xF60))) == 0) && ((*((s32 *) (((u8 *) arg0) + 0xF20))) == 3))
  {
    if (GetLastConnectionState(arg0) == 0)
    {
      return 1;
      return 0;
    }
  }
  return 0;
}

