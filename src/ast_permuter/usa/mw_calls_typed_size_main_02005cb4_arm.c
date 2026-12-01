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


extern s32 target_020bfef8;
extern s32 target_0219f920;
s32 target_020076b4(M2C_UNK *);
s32 target_0208dce0(s32 *);
s32 target_0208dea0(s32, s32);
s32 target_0208e894(s32);
u32 target_0208db34(void *, s32);
void  target_0208bf6c_a3(s32, s32, s32);
void  target_0208d440_a4(void *, s32 *, s32, s32);
void target_0208beb4(void);
void target_0208eff8(s32, s32, u32);

void main_02005cb4_usa_ast(void *arg0)
{
  u32 temp_r0;
  target_020076b4(&target_0219f920);
  target_0208beb4();
  temp_r0 = (*((u32 *) (((u8 *) arg0) + 0xD5030)) = target_0208db34(arg0, 0xD4000));
  target_0208d440_a4(arg0 + 0xD503C, &target_020bfef8, (s32) temp_r0, 0);
  target_0208e894(0);
  target_0208dea0(0, (s32) (*((u32 *) (((u8 *) arg0) + 0xD5030))));
  target_0208dce0((s32 *) (*((u32 *) (((u8 *) arg0) + 0xD5030))));
  target_0208eff8(*((s32 *) (((u8 *) arg0) + 0xD5028)), 0x1000, 0U);
  *((s8 *) (((u8 *) arg0) + 0xD50D3)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xD50D2)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xD50D4)) = 0x7F;
  *((s32 *) (((u8 *) arg0) + 0xD50D8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xD50DC)) = 0x7F;
  target_0208bf6c_a3(0x7F, (s32) (arg0 + 0xD5000), 0);
}



