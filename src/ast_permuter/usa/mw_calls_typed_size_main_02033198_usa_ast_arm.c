/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareObjectAnimationBytes main_02033198_usa_ast
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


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



