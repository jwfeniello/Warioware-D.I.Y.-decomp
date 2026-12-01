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




s32 ov030_02248f04_usa_ast(s8 *arg0, s8 *arg1, s32 arg2)
{
  s32 var_lr;
  s32 var_r4;
  s8 *var_r0;
  s8 *var_r1;
  s8 temp_ip;
  var_r0 = arg0;
  var_r1 = arg1;
  var_r4 = 0;
  var_lr = 0;
  if (arg2 > 0)
  {
    do
    {
      temp_ip = *var_r1;
      if (!(temp_ip == 0))
      {
        var_r4 += 1;
        var_r1 += 1;
        *var_r0 = temp_ip;
        var_r0 += 1;
      }
      else
      {
        *var_r0 = 0;
        var_r0 += 1;
      }
      var_lr = var_lr + 1;
    }
    while (var_lr < arg2);
  }
  return var_r4;
}



