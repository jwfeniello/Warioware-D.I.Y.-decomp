/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeChannelBuffers_0201a950 main_0201a950_usa_ast
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define CallChannelFreeCallback target_0201e2ac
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


extern s32 *target_021a2b34;
void FreeChannelPtrIfSet_0201a9a0(s32 *, void *);
void FreeChannelPtrIfSet_0201a9c4(s32 *, void *);
void CallChannelFreeCallback(void *, s32);

void FreeChannelBuffers_0201a950(void *arg0)
{
  s32 *new_var;
  s32 temp_r1;
  new_var = target_021a2b34;
  temp_r1 = *((s32 *) (((u8 *) arg0) + 0x14));
  if (temp_r1 != 0)
  {
    CallChannelFreeCallback(new_var, temp_r1);
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
  }
  FreeChannelPtrIfSet_0201a9c4(target_021a2b34, arg0 + 0x10);
  FreeChannelPtrIfSet_0201a9a0(target_021a2b34, arg0 + 0xC);
}



