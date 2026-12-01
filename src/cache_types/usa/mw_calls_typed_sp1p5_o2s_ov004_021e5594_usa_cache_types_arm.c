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
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ea6cc;
extern M2C_UNK target_021ea6dc;
extern M2C_UNK target_021ea6fc;
extern M2C_UNK target_021ea77c;
extern M2C_UNK target_021eb480;
extern M2C_UNK target_021ee398;
extern s16 target_021a2b76;
extern s32 target_021a2760;
extern s32 target_021a2d24;
extern s32 target_021b5d24;
extern s32 target_021f0db8;
extern u64 target_020b3f68_pair();
extern u8 target_021a2b5c;
extern u8 target_021a2b5d;
extern u8 target_021a2b62;
extern u8 target_021a2b71;
extern u8 target_021a2b73;
s16 target_021ea4b8(void *, u8);
s16 target_021ea560(void *, u8);
s32 target_02007eb0(s32);
s32 target_0202a29c(M2C_UNK *, s32);
s32 target_0202a328(void *);
s32 target_020b3f68(s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
u8 target_0202a4d8(M2C_UNK *, s32, s32);
void target_01ff8364(void *);
void target_01ff84c8(void *, s32, s32, u32, u32, void *, s32, s32);
void target_01ff87fc(void *, s32, s32, s32, s32);
void target_0200136c(M2C_UNK *);
void target_0200274c(void);
void target_020079c0(void *);
void target_02007a40(void *, s32, void *, s32, s32);
void target_02008dec(void *);
void target_0200906c(void *, s32, s32, u32, u32, void *, s32, s32);
void target_02009380(void *, M2C_UNK *, s32, s32);
void target_020095d4(void *, s32);
void target_0200c390(M2C_UNK *, s32);
void target_0200d814(void *);
void target_0200d840(void *, s32);
void target_0200e560(void *, s16, s16);
void target_0200ea20(void *, s32);
void target_0200ef78(void *, void *);
void target_02012198(void *, s32, s32, s32, u8);
void target_0202bff0(s32 *, M2C_UNK *, s32, s32, s32);
void target_02035ad4(void);
void target_02037bd4(void *, void *, u8, s32, s32);
void target_020387d4(void);
void target_0203b2e8(void *);
void target_02043ae4(void *, s32);
void target_021de6b0(s32);
void target_021de738(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void target_021de8ec(void *, s32, s32, s32, s32, s32, s32, s32);
void target_021dea48(void *, s32, s32);
void target_021deb3c(void *, s32, void *, s32, s32, s32);
void target_021ded94(void *, s32, s32);
void target_021dfe7c(void *);
void target_021e4c04(void *, s16);
void target_021e4eb4(void *, s32, u16, s32, u8);
void target_021e4f64(void *, s32);
void target_021e634c(void *, s16);
void target_021e6848(void *);

void ov004_021e5594_usa_cache_types(void *arg0, u8 arg1) {
    switch (arg1) {
case 0:
        target_02037bd4(arg0, arg0 + 0x16240, 0U, 1, 0);
        target_02037bd4(arg0, arg0 + 0x163B0, 0U, 0, 0);
        target_02037bd4(arg0, arg0 + 0x16520, 0U, 0, 0);
        target_0200d840(arg0 + 0x16264, 3);
        target_0200d814(arg0 + 0x163D4);
        target_0200e560(arg0 + 0x163B0, 0, 0);
        target_0200d814(arg0 + 0x16544);
        target_0200e560(arg0 + 0x16520, 0, 0);
        break;

case 1:
        target_02037bd4(arg0, arg0 + 0x16240, 0U, 0, 0);
        target_02037bd4(arg0, arg0 + 0x163B0, 0U, 1, 0);
        target_02037bd4(arg0, arg0 + 0x16520, 0U, 0, 0);
        target_0200d814(arg0 + 0x16264);
        target_0200e560(arg0 + 0x16240, 0, 0);
        target_0200d840(arg0 + 0x163D4, 3);
        target_0200d814(arg0 + 0x16544);
        target_0200e560(arg0 + 0x16520, 0, 0);
        break;

case 2:
        target_02037bd4(arg0, arg0 + 0x16240, 0U, 0, 0);
        target_02037bd4(arg0, arg0 + 0x163B0, 0U, 0, 0);
        target_02037bd4(arg0, arg0 + 0x16520, 0U, 1, 0);
        target_0200d814(arg0 + 0x16264);
        target_0200e560(arg0 + 0x16240, 0, 0);
        target_0200d814(arg0 + 0x163D4);
        target_0200e560(arg0 + 0x163B0, 0, 0);
        target_0200d840(arg0 + 0x16544, 3);
        break;
}
}
