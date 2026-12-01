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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e37bc;
extern M2C_UNK target_021e5540;
extern M2C_UNK target_021e56d0;
extern M2C_UNK target_021e56dc;
extern M2C_UNK target_021e56f4;
extern M2C_UNK target_021e5700;
extern M2C_UNK target_021e5da6;
extern M2C_UNK target_021e5da8;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2bec;
extern s32 target_021a2bf0;
extern s32 target_021a2c34;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 target_021e63a4;
extern s32 target_021e63b0;
extern s32 target_021e63d0;
extern s32 target_021e63f0;
extern s32 target_021e6400;
extern s32 target_021e6410;
extern s32 target_021e6434;
extern s32 target_021e64c4;
extern s32 target_021e64d4;
extern s32 target_021e6514;
extern s32 target_021e6524;
extern "C" s32 target_0200604c(void *, s32);
extern "C" s32 target_02007eb0(s32);
extern "C" s32 target_0202da58(void *);
extern "C" s32 target_02039df4(void);
extern "C" s8 * target_0200c3cc(M2C_UNK *, s32);
extern "C" void * target_02008c44(void *);
extern "C" void target_01ff8364(void *);
extern "C" void target_0200136c(M2C_UNK *);
extern "C" void target_0200274c(void);
extern "C" void target_02003b50(void *);
extern "C" void target_02003e9c(void);
extern "C" void target_02005b84(void *, s32);
extern "C" void target_02005ba4(void *, s32);
extern "C" void target_02005bb0(void *, s32);
extern "C" void target_02005f30(void *, s32);
extern "C" void target_02005f8c(void *, s32);
extern "C" void target_02007a58(s32, M2C_UNK *, s32);
extern "C" void target_020085c0(s32, s32);
extern "C" void target_020088e0(s32, M2C_UNK *, s32, s32);
extern "C" void target_02008c18(void *);
extern "C" void target_02008dec(void *);
extern "C" void target_02008e20(void *, u16);
extern "C" void target_02008fe0(void *, s32, s32, void *);
extern "C" void target_02009380(void *, M2C_UNK *, s32, s32);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_0200c390(M2C_UNK *, s32);
extern "C" void target_0200d814(void *);
extern "C" void target_0200d840(void *, s32);
extern "C" void target_0200e47c(void *);
extern "C" void target_0200e4a4(void *);
extern "C" void target_0200e560(void *, s16, s16);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200ee2c(void *, s32);
extern "C" void target_0200ef44(void *, s16, s16);
extern "C" void target_0200ef78(void *, void *);
extern "C" void target_0200f084(void *, s16, s32, u16, u8);
extern "C" void target_0200f274(void *, u16);
extern "C" void target_02011960(void *, s32, s32);
extern "C" void target_02012198(void *, s32, s32, s32, u8);
extern "C" void target_0202be60(M2C_UNK *, s32 *, s32, u32, s32);
extern "C" void target_0202c25c(M2C_UNK *);
extern "C" void target_02035ad4(void);
extern "C" void target_020378f8(void *, s32, s32);
extern "C" void target_02037bd4(void *, void *, u8, s32, s32);
extern "C" void target_02038ca0(void *, void *, s32);
extern "C" void target_02038cf0(void);
extern "C" void target_02038d04(void *);
extern "C" void target_02038de4(void *, s32);
extern "C" void target_02039d4c(void *, s32);
extern "C" void target_0203b2e8(void *);
extern "C" void target_021e2464(void *);
extern "C" void target_021e2c6c(void *);
extern "C" void target_021e2d8c(void *);
extern "C" void target_021e2f18(void *);
extern "C" void target_021e3118(void *);
extern "C" void target_021e3244(void *);
extern "C" void target_021e3578(void *);


struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void ov008_021deca4_usa_embedded_dispatch(void *arg0) {
    target_02038cf0();
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    target_02038d04(arg0);
    target_020378f8(arg0, 0x20, M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x24ABC) << 0x1C) >> 0x1F) == 0) {
        return;
    }
    target_02039d4c(arg0, target_021a2c34);
}