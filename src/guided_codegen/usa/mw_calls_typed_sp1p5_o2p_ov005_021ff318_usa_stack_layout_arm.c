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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b84;
extern s32 target_021a2bc8;
extern u64 target_020b4174_pair();
extern void *target_021a2b34;
s32 target_020199fc(void *, void *);
s32 target_02019c64(void *, void *);
s32 target_0201d91c(void *);
s32 target_0201daf4(void *);
s32 target_0201dc78(void *);
s32 target_020b4174(s32, s32);
s32 target_021fe940(void *, s32, s32, s32);
u32 target_0201e1ac(void *, s32);
u32 target_0201e204(void *);
u8 target_0201dc54(void *);
u8 target_021e5a34(void *, s32);
void target_02005bb0(void *, s32);
void target_0200aa2c(void *, s16);
void target_0200ea20(void *, s32);
void target_020186dc(void *);
void target_02018744(void *, s32);
void target_0201896c(void *, void *, s32);
void target_02018c48(void *, void *, s32);
void target_021e6cbc(void *);
void target_021fecd8(void *);
void target_021fee74(void *, s32);
void target_02201a5c(void *, void *, s32, s32);

s32 ov005_021ff318_usa_stack_layout(void *arg0, s32 arg1, s32 arg2) {
  s32 var_ip;
  s32 var_r3;

  var_r3 = 0;
  for (var_ip = 0; var_ip < 10; var_ip++) {
    if (arg1 == ((var_ip * 0x170) + (s32)(arg0 + 0xe3fc))) {
      var_r3 = var_ip;
      break;
    }
  }
  if (var_r3 == target_021a2bc8) {
    return 0;
  }
  target_021a2bc8 = var_r3;
  target_021a2b84 = -1;
  target_021fecd8(arg0);
  target_02201a5c(arg0, (void *)arg1, 1, 1);
  target_021fee74(arg0, arg2);
  return 1;
}
