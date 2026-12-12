/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PropagateObjectRuleFlags itcm_01ffde6c_usa_ast
#define _s32_div_f target_020b3f68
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020b7d0c;
s32 _s32_div_f();
void target_01ffde6c();


void PropagateObjectRuleFlags(s32 arg0, s32 arg1, s32 arg2)
{
  s32 temp_lr;
  s32 temp_r1;
  s32 temp_r3;
  s32 temp_r4_2;
  u16 temp_r4;
  temp_r3 = (arg1 * 0x2A14) + arg0;
  if ((*((u8 *) (((u8 *) temp_r3) + 0x50))) == 0)
  {
    return;
  }
  if ((*((s32 *) (((u8 *) temp_r3) + 0x68))) != 1)
  {
    return;
  }
  temp_r1 = *((s32 *) (((u8 *) temp_r3) + 0x70));
  temp_r4 = 1 << temp_r1;
  temp_r4_2 = arg2 * 2;
  if ((*((u16 *) (((u8 *) (arg0 + (arg2 * 2))) + 0x2777C))) & temp_r4)
  {
    return;
  }
  temp_lr = arg0 + 0x2777C;
  *((u16 *) (((u8 *) temp_lr) + temp_r4_2)) |= temp_r4;
  target_01ffde6c(arg0, temp_r1, arg2);
}



