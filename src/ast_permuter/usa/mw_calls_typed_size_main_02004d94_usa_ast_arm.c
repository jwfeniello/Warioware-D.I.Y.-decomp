/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunPendingDmaFill main_02004d94_usa_ast
#define DmaFillWords32 target_02095408
#define DmaFillHalfwords16 target_02095468
#define MI_StopDma target_0209528c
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


extern u32 DmaFillWords32(u32, s32, s32, u32);
extern u32 DmaFillHalfwords16(u32, s32, s32, u32);
extern void MI_StopDma(u32);

void RunPendingDmaFill(void *arg0)
{
  u8 value0;
  u8 value1;
  u32 value2;
  u32 value3;
  u32 value4;
  u32 value6;
  MI_StopDma(0);
  value0 = *((u8 *) (((u32) arg0) + 0x258));
  if (value0 == 0)
  {
    return;
  }
  value1 = *((u8 *) (((u32) arg0) + 0x259));
  ;
  ;
  if (value1 != 0)
  {
    value4 = *((u32 *) (((u32) arg0) + 0x264));
    DmaFillHalfwords16(0, *((u32 *) (((u32) arg0) + 0x25c)), *((u32 *) (((u32) arg0) + 0x260)), value4);
    return;
  }
  value6 = *((u32 *) (((u32) arg0) + 0x264));
  DmaFillWords32(0, *((u32 *) (((u32) arg0) + 0x25c)), *((u32 *) (((u32) arg0) + 0x260)), value6);
  return;
}



