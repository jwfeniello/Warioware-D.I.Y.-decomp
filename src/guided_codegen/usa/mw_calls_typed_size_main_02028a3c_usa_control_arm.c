/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvertKeyboardTextBuffer main_02028a3c_usa_control
#define SwapHalfwords_02028b58 target_02028b58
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


void SwapHalfwords_02028b58(u16 *, u16 *);

void ConvertKeyboardTextBuffer(s32 arg0, u32 arg1, u8 arg2, u8 arg3)
{
  s32 temp_r1;
  s32 temp_r1_2;
  s32 temp_r1_3;
  s32 temp_r1_4;
  s32 temp_r1_5;
  s32 temp_r1_6;
  s32 temp_r1_7;
  s32 temp_r1_8;
  s32 temp_r1_9;
  s32 var_r4;
  s32 var_r7;
  temp_r1 = (arg1 * 0xB6) + (arg0 + 0x6E0);
  SwapHalfwords_02028b58(temp_r1 + (arg2 * 2), temp_r1 + (arg3 * 2));
  switch (arg1)
  {
    case 1:
    case 2:
      return;

    case 0:
      temp_r1_2 = arg0 + 0xAB4;
      SwapHalfwords_02028b58(temp_r1_2 + (arg2 * 2), temp_r1_2 + (arg3 * 2));
      temp_r1_3 = arg0 + 0xC1E;
      SwapHalfwords_02028b58(temp_r1_3 + (arg2 * 2), temp_r1_3 + (arg3 * 2));
      temp_r1_4 = arg0 + 0xD88;
      SwapHalfwords_02028b58(temp_r1_4 + (arg2 * 2), temp_r1_4 + (arg3 * 2));
      temp_r1_5 = arg0 + 0xEF2;
      SwapHalfwords_02028b58(temp_r1_5 + (arg2 * 2), temp_r1_5 + (arg3 * 2));
      temp_r1_6 = arg0 + 0x105C;
      var_r7 = 0;
      do
    {
      SwapHalfwords_02028b58(((arg2 * 0x18) + temp_r1_6) + (var_r7 * 2), ((arg3 * 0x18) + temp_r1_6) + (var_r7 * 2));
      var_r7 += 1;
    }
    while (var_r7 < 0xC);
      temp_r1_7 = arg0 + 0x2154;
      SwapHalfwords_02028b58(temp_r1_7 + (arg2 * 2), temp_r1_7 + (arg3 * 2));
      temp_r1_8 = arg0 + 0x22BE;
      SwapHalfwords_02028b58(temp_r1_8 + (arg2 * 2), temp_r1_8 + (arg3 * 2));
      temp_r1_9 = arg0 + 0x2428;
      var_r4 = 0;
      do
    {
      SwapHalfwords_02028b58(((arg2 * 6) + temp_r1_9) + (var_r4 * 2), ((arg3 * 6) + temp_r1_9) + (var_r4 * 2));
      var_r4 = var_r4 + 1;
    }
    while (var_r4 < 3);
      return;

    default: break;
  }

}



