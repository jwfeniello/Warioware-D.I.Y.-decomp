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
extern M2C_UNK target_020c97d8;
extern s32 target_020b3d50();
extern s32 target_020c04f0;
extern s32 target_020c06dc;
s16 target_0200e268(void *);
s16 target_0200e290(void *);
s32 target_0200c4e8(s32, s32, s32, s32, s32);
s32 target_0200c51c(s32, s32, s32, s32, s32);
s32 target_0200c574(s32, u16, s32, s32, s32);
s32 target_0200c614(s32, u16, s32, s32, s32);
s32 target_0200c6c0(s32, u16, s32, s32, s32);
s32 target_0200c734(s32, u16, s32, s32, s32);
s32 target_0200c8a8(s32, u16, s32, s32, s32);
s32 target_020aaedc(M2C_UNK *);
s32 target_020b3f68(s32, s32);
s32 target_020b4174(s32, s32);
u16 * target_020059b4(void *);
void * target_02005b54(void *);
void * target_0200ccd0(void *);
void target_0200ca50(s32, u16, s32, s32, s32);
void target_0200cab0(s32, u16, s32, s32, s32);
void target_0200cd1c(void *);
void target_0200d7bc(void *, u16, s16, s16, s16, u8, u8, s16);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void target_020a78d0(void);

void main_0200d4b4_usa_flag_updates(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, u8 *, 0x1C) = (u8) (M2C_FIELD(arg0, u8 *, 0x1C) & ~0x20);
    M2C_FIELD(arg0, s16 *, 0x10) = -2;
    M2C_FIELD(arg0, s16 *, 0x18) = 0;
    {M2C_FIELD(arg0, u8 *, 0x1C) &= ~8;M2C_FIELD(arg0, u8 *, 0x1C) = M2C_FIELD(arg0, u8 *, 0x1C) & ~0x10;}
}
