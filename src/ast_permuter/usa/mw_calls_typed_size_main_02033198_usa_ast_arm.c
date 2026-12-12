/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareObjectAnimationBytes main_02033198_usa_ast
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 GetObjectAnimationByte15(s32, s32, s32);
extern s32 GetObjectAnimationByte16(s32, s32, s32);
extern u8 target_020b7d60[];

s32 CompareObjectAnimationBytes(void *arg0)
{
  u32 value0;
  s32 result3;
  s32 result7;
  u32 value8;
  u32 value9;
  value0 = *((u32 *) (((u32) arg0) + 0xc8));
  if (value0 == 0)
  {
    return 0;
  }
  result3 = GetObjectAnimationByte16(value0, *((u32 *) (((u32) arg0) + 0xe0)), *((u32 *) (((u32) arg0) + 0xe4)));
  result7 = GetObjectAnimationByte15(*((u32 *) (((u32) arg0) + 0xc8)), *((u32 *) (((u32) arg0) + 0xe0)), *((u32 *) (((u32) arg0) + 0xe4)));
  value8 = *((u32 *) (((u32) arg0) + 0xf4));
  value9 = *((u32 *) (((u32) target_020b7d60) + (((!(((u32) value8) != ((u32) 0xffffffffu))) ? (result7) : (value8)) << 2)));
  if (((u32) result3) == ((u32) 1))
  {
    return ((s32) (*((u32 *) (((u32) arg0) + 0xf8)))) >= ((s32) 0x3c000u);
  }
  return ((s32) (*((u32 *) (((u32) arg0) + 0xf8)))) >= ((s32) (value9 * result3));
}

