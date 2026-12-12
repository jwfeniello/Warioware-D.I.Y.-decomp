/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferReadyToSend main_02025148_usa_ast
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




s32 IsTransferReadyToSend(void *arg0)
{
  u8 value0;
  u8 value1;
  u8 value2;
  u8 value3;
  value0 = *((u8 *) (((u32) arg0) + 0xfdd));
  if (((u32) value0) == ((u32) 0))
  {
    ;
  }
  if ((!(((u32) value0) == ((u32) 0))) || (((u32) (*((u8 *) (((u32) arg0) + 0xfc6)))) != ((u32) 0)))
  {
    return 0;
  }
  value2 = *((u8 *) (((u32) arg0) + 0xfc3));
  if (((u32) value2) == ((u32) 0))
  {
    return 0;
  }
  value3 = *((u8 *) (((u32) arg0) + 0xfc7));
  if (((u32) value3) == ((u32) 0))
  {
  }
  else
  {
  }
  return (((u32) value3) == ((u32) 0)) ? (1) : (0);
}



