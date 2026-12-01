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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021e1ee8;
extern M2C_UNK target_021e2f9c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021e2110;
extern s32 target_021e3424;
extern s32 target_021e3458;
extern s32 target_021e3464;
extern "C" s32 target_02007eb0(s32);
extern "C" s8 * target_0200c3cc(M2C_UNK *, s32);
extern "C" u32 target_02007a6c(void *, M2C_UNK *, s32, s32, u32);
extern "C" void * target_021de6a4(void *);
extern "C" void * target_021de7dc(void *);
extern "C" void target_01ff87cc(void *, s32, s32);
extern "C" void target_0200136c(M2C_UNK *);
extern "C" void target_0200274c(void);
extern "C" void target_02005f30(void *, s32);
extern "C" void target_02005f8c(void *, s32);
extern "C" void target_02007a58(s32, M2C_UNK *, s32);
extern "C" void target_02008ddc(void *, s16, s32);
extern "C" void target_02008e20(void *, u16);
extern "C" void target_02008fac(void *, s32, void *);
extern "C" void target_0200906c(void *, s32, s32, u32, u32, void *, s32, s32);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_0200aff0(s32, M2C_UNK *, s32, s32);
extern "C" void target_0200c390(M2C_UNK *, s32);
extern "C" void target_0200d814(void *);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_020123a0(void **, s32, s32, s16, s32, s32, s32, s32, s32, s8 *, s32, void *, s32, s32, s32);
extern "C" void target_02035ad4(void);
extern "C" void target_021e0834(void *, s16, s16);
extern "C" void target_021e1208(void *, s32, s32);
extern "C" void target_021e15a0(void *);
extern "C" void target_021e1948(void *);
extern "C" void target_021e1d7c(void *, s32, s32);


typedef struct { u32 first, second; } EditorPair;


struct TitleSprite { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void position(int); };
struct TitleBlock { u8 pad[10176]; u8 item; }; struct TitleScene { u8 gap[232]; TitleBlock block; };

extern "C" void ov000_021e16cc_usa_title_layout(void *arg0) {
    s32 var_r8;

    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xC0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xBC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x12;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x13;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x13C) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14C) = 1;
    target_02008ddc(&target_021a0b20, 3, 0);
    target_02008e20(&target_021a0b20, 0U);
    target_02008ddc(&target_021a0b34, 3, 0);
    target_02008e20(&target_021a0b34, 0U);
    target_021e1d7c(arg0, 0x14, 19);
    target_01ff87cc(&((TitleBlock *)((u8 *)((u8 *)arg0)+232))->item, 0x15, 0);
    target_021e1d7c(arg0, 0x24, 18);
    target_02007a6c((void *) ((0xC * target_02007eb0(0x24)) + (s32) &target_021a0a6c), M2C_FIELD(&target_021e2f9c, s32 **, 0x4C), 0, 0, 0x40U);
    target_01ff87cc(((u8 *)arg0) + 0x2880, 0x25, 0);
    target_0200906c(&target_021a0b34, 0, 0, 0x20U, 0x18U, ((u8 *)arg0) + 0x2B28, 0, 0x18);
    var_r8 = 0;
    *M2C_FIELD(&target_021a0a6c, s16 **, 4) = 0x7FFF;
    *M2C_FIELD(&target_021a0a6c, s16 **, 0x1C) = 0x7FFF;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = 6;
    do {
        target_0200ea20((void *) ((var_r8 * 0x170) + (s32) (((u8 *)arg0) + 0x2CC0)), 0);
        var_r8 += 1;
    } while (var_r8 < 0x24);
    target_0200ea20(((u8 *)arg0) + 0x5390, 1);
    target_0200ea20(((u8 *)arg0) + 0x5500, 1);
    target_0200ea20(((u8 *)arg0) + 0x5670, 1);
    M2C_FIELD(arg0, s16 *, 0x57F6) = 0x64;
    target_0200ea20(((u8 *)arg0) + 0x57E0, 1);
    M2C_FIELD(arg0, s16 *, 0x5966) = 0x84;
    target_0200ea20(((u8 *)arg0) + 0x5950, 1);
    target_0200ea20(((u8 *)arg0) + 0x5AC0, 1);
    ((TitleSprite *)((u8 *)((u8 *)arg0) + 0x5500))->position(0x78000);
    M2C_FIELD(arg0, u16 *, 0x57D4) = (u16) (M2C_FIELD(arg0, u16 *, 0x57D4) & ~0xC00);
    M2C_FIELD(arg0, s32 *, 0x9820) = 0;
    M2C_FIELD(arg0, s32 *, 0x9824) = 0;
    M2C_FIELD(arg0, s32 *, 0x9828) = 0;
    M2C_FIELD(arg0, s8 *, 0x982C) = 0;
    M2C_FIELD(arg0, s8 *, 0x982D) = 0;
    target_021e1948(arg0);
    target_021e1208(arg0, 0x13, 0);
    M2C_FIELD(arg0, s8 *, 0x983A) = 0;
    M2C_FIELD(arg0, s8 *, 0x983B) = 0;
    M2C_FIELD(arg0, s32 *, 0x9800) = 0xE;
}