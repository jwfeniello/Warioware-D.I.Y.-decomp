/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSampleRingBuffer main_02017e8c_usa_ast
#define PushRingBufferByte target_02017ef0
#define EstimateMode target_020180a4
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

u8 EstimateMode();
void PushRingBufferByte();


void AdvanceSampleRingBuffer(void *arg0)
{
  u8 *new_var;
  u8 temp_r0;
  s8 temp_r0_2;
  PushRingBufferByte(arg0 + 0xC);
  temp_r0 = EstimateMode(arg0, 8U);
  PushRingBufferByte(arg0 + 0x34, temp_r0);
  *((s32 *) (((u8 *) arg0) + 4)) = (s32) ((*((s32 *) (((u8 *) arg0) + 4))) + 1);
  new_var = (u8 *) arg0;
  ;
  if (temp_r0 == 0)
  {
    *((u8 *) (((u8 *) arg0) + 8)) = (u8) (((*((u8 *) (((u8 *) arg0) + 8))) & (~1)) | 1);
    return;
  }
  if ((((u32) ((*((u8 *) (new_var + 8))) << 0x1F)) >> 0x1F) != 0)
  {
    *((u8 *) (((u8 *) arg0) + 8)) = (u8) ((*((u8 *) (((u8 *) arg0) + 8))) | 2);
  }
}



