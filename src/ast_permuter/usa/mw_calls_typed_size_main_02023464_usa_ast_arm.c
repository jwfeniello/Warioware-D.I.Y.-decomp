/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitQueuedStateTransitions main_02023464_usa_ast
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




void CommitQueuedStateTransitions(u8 *arg0)
{
  s32 temp_r1;
  s32 var_r3;
  void *temp_r1_2;
  void *temp_r2;
  if ((*((u8 *) (((u8 *) arg0) + 0xF61))) == 0)
  {
    return;
  }
  var_r3 = 0;
  if ((*((u8 *) (((u8 *) arg0) + 0xF62))) == 0)
  {
    *((s32 *) (((u8 *) arg0) + 0xF1C)) = (s32) (*((s32 *) (((u8 *) arg0) + 0xF20)));
    do
    {
      temp_r2 = arg0 + (var_r3 * 4);
      temp_r1 = *((s32 *) (((u8 *) temp_r2) + 0xF24));
      var_r3 += 1;
      *((s32 *) (((u8 *) temp_r2) + 0xF20)) = temp_r1;
    }
    while (var_r3 < 0xF);
    *((s32 *) (((u8 *) arg0) + 0xF5C)) = 3;
  }
  else
  {
    do
    {
      temp_r1_2 = arg0 + (var_r3 * 4);
      *((s32 *) (((u8 *) temp_r1_2) + 0xF20)) = 3;
      var_r3 += 1;
    }
    while (var_r3 < 0x10);
  }
  *((s8 *) (((u8 *) arg0) + 0xF60)) = 0;
  *((u8 *) (((u8 *) arg0) + 0xF61)) = 0U;
  *((u8 *) (((u8 *) arg0) + 0xF62)) = 0U;
}



