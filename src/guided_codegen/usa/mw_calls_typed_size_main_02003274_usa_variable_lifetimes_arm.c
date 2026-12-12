/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitCardReadStatus main_02003274_usa_variable_lifetimes
#define CardReadStatusByte target_02003068
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u8 target_020c94a8[];
extern unsigned char CardReadStatusByte();

int  WaitCardReadStatus(int a1)
{
  int v4; 
  unsigned int v3; 
  int v2; 

  v2 = 1;
  v3 = CardReadStatusByte((*(u32 *)(target_020c94a8 + 0x44)));
  (*(u32 *)(target_020c94a8 + 0x30)) = v3;
  if ( (v3 & 0x80) != 0 )
    return 0;
  v4 = (*(volatile u16 *)0x4000006u);
  while ( (v3 & 0x20) == 0 )
  {
    if ( a1 >= 0 && v4 != (*(volatile u16 *)0x4000006u) )
    {
      if ( ++v2 > a1 )
        return 0;
      v4 = (*(volatile u16 *)0x4000006u);
    }
    v3 = CardReadStatusByte((*(u32 *)(target_020c94a8 + 0x44)));
    (*(u32 *)(target_020c94a8 + 0x30)) = v3;
    if ( (v3 & 0x80) != 0 )
      return 0;
  }
  (*(u32 *)(target_020c94a8 + 0x2c)) = (v3 >> 2) & 3;
  return 1;
}
