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


extern void *target_0225585c;
s32  target_02245e6c_a1(s32);
void  target_022471f0_a3(s32, s32, s32);
void target_02245f6c(void);
void target_02245f80(void);

s32 ov030_02246bd0_usa_ast(s32 arg0)
{
  u8 *new_var;
  s32 var_r5;
  var_r5 = 0;
  target_02245f6c();
  new_var = ((u8 *) target_0225585c) + 0xC;
  if (target_0225585c != 0)
  {
    if (((*((s32 *) (((u8 *) target_0225585c) + 8))) == arg0) && ((*((s32 *) (((u8 *) (*((void **) new_var))) + 4))) == 0))
    {
      *((s32 *) (((u8 *) (*((void **) (((u8 *) target_0225585c) + 0xC)))) + 4)) = 1;
      target_022471f0_a3((s32) (*((void **) (((u8 *) target_0225585c) + 0xC))), *((s32 *) (((u8 *) target_0225585c) + 0x10)), 1);
      var_r5 = 1;
    }
  }
  if (var_r5 == 0)
  {
    var_r5 = target_02245e6c_a1(arg0);
  }
  target_02245f80();
  return var_r5;
}



