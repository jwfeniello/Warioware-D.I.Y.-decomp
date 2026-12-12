/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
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


M2C_UNK MemCopyAsm();
extern M2C_UNK (*target_021cdb84)(u8 *);
extern s32 target_020817bc();
extern u8 *(*target_021cdb58)(u32);
u32 target_0207e57c();

s32 main_020829fc_usa_ast(u8 *arg0, u32 arg1, u8 *arg2, s32 arg3, void *arg4)
{
  u8 *sp8;
  s32 sp4;
  u8 *temp_r0;
  s32 var_r5;
  s32 var_r6;
  s32 var_r7;
  u32 temp_r0_2;
  u32 temp_r11;
  u32 var_r9;
  u8 *var_r10;
  u8 *var_r8;
  var_r9 = arg1;
  var_r10 = arg0;
  sp8 = *((u8 **) (((u8 *) arg4) + 0xC));
  var_r8 = arg2;
  var_r5 = var_r9 + arg3;
  sp4 = 0;
  loop_1:
  if (var_r5 > 0xB4F)
  {
    var_r6 = 0xB4F;
  }
  else
  {
    var_r6 = var_r5;
  }

  temp_r0 = target_021cdb58(var_r6 + 0x19);
  if (temp_r0 != 0)
  {
    if (var_r9 >= ((u32) var_r6))
    {
      var_r7 = var_r6;
    }
    else
    {
      var_r7 = (s32) var_r9;
    }
    temp_r11 = var_r6 - var_r7;
    MemCopyAsm(var_r10, temp_r0 + 5, (u32) var_r7);
    var_r10 = &var_r10[var_r7];
    var_r9 -= var_r7;
    MemCopyAsm(var_r8, &(temp_r0 + 5)[var_r7], temp_r11);
    *((u8 *) (((u8 *) temp_r0) + 0)) = 0x17;
    *((s8 *) (((u8 *) temp_r0) + 1)) = 3;
    *((s8 *) (((u8 *) temp_r0) + 2)) = 0;
    *((s8 *) (((u8 *) temp_r0) + 3)) = (s8) (var_r6 >> 8);
    var_r8 = &var_r8[temp_r11];
    *((s8 *) (((u8 *) temp_r0) + 4)) = (s8) var_r6;
    temp_r0_2 = target_020817bc(sp8, temp_r0);
    if (target_0207e57c(temp_r0, temp_r0_2, 0, 0, arg4) < temp_r0_2)
    {
      var_r6 = 0;
    }
    target_021cdb84(temp_r0);
    var_r5 -= var_r6;
    sp4 += var_r6;
    if ((var_r5 != 0) && (var_r6 != 0))
    {
      goto loop_1;
    }
  }
  return sp4;
}



