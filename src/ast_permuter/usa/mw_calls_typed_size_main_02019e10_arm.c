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


void target_0201856c(s32);
void target_0201cd90(s32, u32);

void main_02019e10_usa_ast(s32 arg0, s32 arg1)
{
  u32 var_r4;
  u8 *new_var;
  if (arg1 == 0)
  {
    target_0201856c(0x5FD);
  }
  var_r4 = 0;
  do
  {
    new_var = (u8 *) (arg0 + (var_r4 * 4));
    if ((*((s32 *) (new_var + 0x16D4))) == arg1)
    {
      target_0201cd90(arg0, var_r4);
    }
    var_r4 += 1;
  }
  while (var_r4 < 0x10U);
}



