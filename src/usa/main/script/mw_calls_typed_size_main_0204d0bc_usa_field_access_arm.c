/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadScriptedTouchPosition main_0204d0bc_usa_field_access
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 gTouchInput[];
extern unsigned short * GetTouchPosition();
extern void MoveWidgetToAbsolutePositionAlt();

void  ReadScriptedTouchPosition(void *a1)
{
  unsigned short *v2; 
  unsigned short v3; 

  if ( *((u32 *)a1 + 72) != 0 )
  {
    v2 = (unsigned short *)GetTouchPosition(((void *)gTouchInput));
    v3 = 1;
    while ( v2 != 0 )
    {
      if ( v2[2] != 0 )
      {
        *(u32 *)(*((u32 *)a1 + 72) + 244) = 0;
        MoveWidgetToAbsolutePositionAlt(*((void **)a1 + 72), (short)*v2, (short)(v2[1] + 192), v3, 1u);
        return;
      }
      v2 += 4 * *((unsigned char *)a1 + 220);
      ++v3;
      if ( (unsigned int)v2 >= *((u32 *)a1 + 194) + 8 * *((u32 *)a1 + 56) )
        return;
    }
  }
}
