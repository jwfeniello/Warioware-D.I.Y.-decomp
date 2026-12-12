/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetIrqDisableBit target_02094b80
#define MemCopyAsm target_020956d8
#define DisableIrq target_02094b6c
#define memcmp target_020a8d1c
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

M2C_UNK SetIrqDisableBit();
M2C_UNK MemCopyAsm();
extern u8 target_021cf388;
s32 DisableIrq();
s32 memcmp();


void main_0207fb90_usa_ast(u8 *arg0)
{
  s32 var_r4;
  s32 temp_r5;
  u8 *var_r6;
  temp_r5 = DisableIrq();
  var_r4 = 0;
  var_r6 = &target_021cf388;
  *((s8 *) (((u8 *) arg0) + 0x30)) = 0;
  loop_1:
  if ((*((u8 *) (((u8 *) var_r6) + 0x5A))) != 0)
  {
    if (((*((s32 *) (((u8 *) var_r6) + 0x54))) == 0) && ((*((u16 *) (((u8 *) var_r6) + 0x58))) == 0))
    {
      if (memcmp(var_r6, ((void *) arg0) + 0x74, 0x20) == 0)
      {
        MemCopyAsm(((void *) var_r6) + 0x20, arg0, 0x30);
        *((s8 *) (((u8 *) arg0) + 0x30)) = 1;
      }
      else
      {
        goto block_8;
      }
    }
    else
    {
      goto block_8;
    }
  }
  else
  {
    block_8:
    var_r4 += 1;

    var_r6 += 0x5C;
    if (var_r4 < 4)
    {
      goto loop_1;
    }
  }

  SetIrqDisableBit(temp_r5);
}



