/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateTextEditorLines main_0203cd60_usa_related_routine
#define GetUtf8SequenceLength target_020011ec
#define IsCharNull3 target_0203ce38
#define IsBlankChar target_0203ce5c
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


s32 GetUtf8SequenceLength();
s32 IsCharNull3();
s32 IsBlankChar();

s32 ValidateTextEditorLines(void *arg0)
{
  s32 temp_r4;
  s32 temp_r5;
  s32 var_r6;
  var_r6 = 0;
  ;
  for (; var_r6 < *(int *)((u8 *)arg0+0xb4d8); var_r6 += 1)
  {
    temp_r4 = var_r6 * 3;
    GetUtf8SequenceLength((arg0 + 0xB4E0) + temp_r4);
    if (IsCharNull3(arg0, (arg0 + 0xB4E0) + temp_r4) != 0)
    {
      return 1;
    }
    if (IsBlankChar(arg0, (arg0 + 0xB4E0) + temp_r4) == 0)
    {
      return 0;
    }
  }

  return 1;
}
