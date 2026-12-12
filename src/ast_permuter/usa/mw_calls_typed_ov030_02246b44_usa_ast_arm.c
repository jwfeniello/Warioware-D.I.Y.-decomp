/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRequestQueue target_02245d60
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


extern s32 SetRequestQueue();
extern s32 target_02245f6c();
extern s32 target_02245f80();
extern s32 target_02255850;
void target_02246050();

s32 ov030_02246b44_usa_ast(void *arg0)
{
  s32 temp_r0;
  if ((*((s32 *) (((u8 *) arg0) + 0))) != 0)
  {
    target_02255850 = 0xB;
    return -1;
  }
  if (((*((s32 *) (((u8 *) arg0) + 0x40))) == 1) && ((*((s32 *) (((u8 *) arg0) + 0x38))) == 0))
  {
    target_02255850 = 0xB;
    return -1;
  }
  target_02245f6c();
  temp_r0 = SetRequestQueue(arg0);
  if (!(temp_r0 < 0))
  {
    *((s32 *) (((u8 *) arg0) + 0)) = 1;
    target_02246050();
  }
  else
  {
    target_02255850 = 1;
  }
  target_02245f80();
  return temp_r0;
}



