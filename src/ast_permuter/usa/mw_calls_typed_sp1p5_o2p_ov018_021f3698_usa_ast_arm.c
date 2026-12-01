/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021fef78;
extern M2C_UNK target_021fef80;
extern M2C_UNK target_0220b5dc;
extern M2C_UNK target_0220b5de;
extern s32 target_021a2bf4;
extern s32 target_021a2bfc;
extern s32 target_021a2c24;
extern u64 target_020b3f68_pair();
extern u8 *target_021a2c1c;
s16 target_021f44b0(void *);
s32 target_02039a64(void *, void *, s32, s32);
s32 target_0208e9f8(s32, s32, s32, s32, s32, s32);
s32 target_020b3f68(s32, s32);
s32 target_021ed3c8(u8 *, s32);
s32 target_021f78e4(void *);
s32 target_021f7928(void *);
s32 target_021f79a0(void *);
s32 target_021f79c0(void);
s32 target_021f7a8c(void *, s32);
u8 target_021f78a0(void *);
void target_0200aa2c(void *, s16);
void target_0200d814(void *);
void target_0200e560(void *, s16, s16);
void target_0200ea20(void *, s32);
void target_0200f084(void *, s16, s32, u16, u8);
void target_02011960(void *, s32, s32);
void target_0208c368(void **, s8);
void target_0208c3d0(void **, s32, s8);
void target_0208c3f0(void **, u16);
void target_020956d8(void *, u32, u32);
void target_021f3560(void *);
void target_021f3698(void *);
void target_021f374c(void *);
void target_021f38f0(void *);
void target_021f4464(void *, s32, s16, s16);
void target_021f4510(void *);
void target_021f6f18(void *);
void target_021f75bc(void *, s32);


void ov018_021f3698_usa_ast(void *arg0)
{
  s32 temp_r4;
  void *temp_r0;
  if (target_021f79a0(arg0) != 0)
  {
    return;
  }
  temp_r4 = target_021f78a0(arg0) + 6;
  temp_r0 = arg0;
  temp_r0 = temp_r0 + 0xB284;
  if (temp_r4 < 0xA)
  {
    target_0200ea20(temp_r0, 0);
    target_0200aa2c(arg0 + 0xB4BC, (s16) (temp_r4 + 0x185));
    return;
  }
  target_0200ea20(temp_r0, 1);
  target_0200aa2c(arg0 + 0xB34C, (s16) (target_020b3f68(temp_r4, 0xA) + 0x185));
  target_0200aa2c(arg0 + 0xB4BC, (s16) (((u32) (((u64) target_020b3f68_pair(temp_r4, 0xA)) >> 32)) + 0x185));
}



