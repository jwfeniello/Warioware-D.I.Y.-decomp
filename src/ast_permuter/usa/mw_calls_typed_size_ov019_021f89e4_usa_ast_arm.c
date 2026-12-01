/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


extern u32 target_02030a34(u32, u32, u32);
extern u32 target_02030fec(u32, u32);
extern u8 target_021cb850[];
extern void target_0200aa2c(u32, u32);
extern void target_0200ea20(u32, u32);
extern void target_0200ef78(u32, u32);

void ov019_021f89e4_usa_ast(void *arg0)
{
  u32 value0;
  u32 result2;
  u32 result6;
  u32 new_var;
  value0 = *((u32 *) (((u32) arg0) + 0x2b814));
  new_var = (u32) arg0;
  if (((u32) value0) != ((u32) 0xffffffffu))
  {
    result2 = target_02030a34(*((u32 *) ((u32) target_021cb850)), value0, 0);
    if (((u32) result2) != ((u32) 0))
    {
      target_0200ef78(new_var + 0x7d68, ((*((u32 *) (new_var + 0x2b814))) * 0x118u) + (new_var + 0x5db98));
      result6 = target_02030fec(*((u32 *) ((u32) target_021cb850)), *((u32 *) (new_var + 0x2b814)));
      target_0200aa2c(new_var + 0x7e30, ((s32) ((result6 + 0x4d) << 0x10u)) >> 0x10u);
      target_0200ea20(((u32) arg0) + 0x7d68, 1);
      return;
    }
  }
  target_0200ea20(new_var + 0x7d68, 0);
  return;
}



