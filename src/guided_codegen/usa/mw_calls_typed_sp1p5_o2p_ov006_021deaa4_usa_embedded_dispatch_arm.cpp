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
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e17a0;
extern s32 target_020ca010;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 target_021e136c;
extern s32 target_021e13ac;
extern s32 target_021e146c;
extern s32 target_021e1a2c;
extern s32 target_021e1aec;
extern s32 target_021e1da4;
extern s32 target_021e1ea4;
extern s32 target_021e2064;
extern s32 target_021e2074;
extern s32 target_021e2080;
extern s32 target_021e208c;
extern s32 target_021e209c;
extern s32 target_021e20ac;
extern s32 target_021e20bc;
extern s32 target_021e20cc;
extern s32 target_021e20d8;
extern s32 target_021e20e4;
extern s32 target_021e20f0;
extern s32 target_021e2104;
extern s32 target_021e2118;
extern s32 target_021e212c;
extern s32 target_021e2148;
extern u8 target_021a2d4c;
extern u8 target_021a2d5f;
extern "C" s32 target_01ff8540(void *, M2C_UNK *, s32, s32);
extern "C" s32 target_0200604c(void *, s32);
extern "C" s32 target_02088374(void *, u32);
extern "C" s8 * target_0200c3cc(M2C_UNK *, s32);
extern "C" u32 * target_0200b288(void *, M2C_UNK *, s32);
extern "C" u32 * target_0200b360(void *, M2C_UNK *, s32);
extern "C" u32 target_0200e360(void *);
extern "C" u8 target_020437b0(void *);
extern "C" void target_01ff8364(void *);
extern "C" void target_0200136c(M2C_UNK *);
extern "C" void target_02002298(void *, s32);
extern "C" void target_0200274c(void);
extern "C" void target_02003b50(void *);
extern "C" void target_02003e9c(void);
extern "C" void target_02005ba4(void *, s32);
extern "C" void target_02005f30(void *, s32);
extern "C" void target_02005f8c(void *, s32);
extern "C" void target_02007f08(M2C_UNK *, s32, M2C_UNK *, s32);
extern "C" void target_020088e0(s32, M2C_UNK *, s32, s32);
extern "C" void target_02008d08(void *, u32);
extern "C" void target_02008dec(void *);
extern "C" void target_02008e20(void *, u16);
extern "C" void target_02009380(void *, M2C_UNK *, s32, s32);
extern "C" void target_02009b20(M2C_UNK *);
extern "C" void target_02009b8c(M2C_UNK *);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_0200aff0(s32, M2C_UNK *, s32, s32);
extern "C" void target_0200c2e0(M2C_UNK *, s32);
extern "C" void target_0200c390(M2C_UNK *, s32);
extern "C" void target_0200d75c(s16, u8, s32, s32, s32, s32);
extern "C" void target_0200d814(void *);
extern "C" void target_0200e4a4(void *);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200ee98(void *);
extern "C" void target_0200f274(void *, u16);
extern "C" void target_02010eb0(void *, void *);
extern "C" void target_020114b0(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
extern "C" void target_020118bc(void *, s32, s32, s32);
extern "C" void target_02012198(void *, s32, s32, s32, u8);
extern "C" void target_02018318(void *);
extern "C" void target_02018384(void *);
extern "C" void target_02018410(void *);
extern "C" void target_0202c25c(M2C_UNK *);
extern "C" void target_02035678(void *);
extern "C" void target_02035ad4(void);
extern "C" void target_02037bd4(void *, void *, u8, s32, s32);
extern "C" void target_020386ec(void *, void *, s32, s32);
extern "C" void target_02038880(void *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
extern "C" void target_02038bbc(M2C_UNK *, void *, s8 *);
extern "C" void target_02038c68(void *);
extern "C" void target_02039948(void *);
extern "C" void target_0203a7c8(s32);
extern "C" void target_0203ac8c(void *, s32, s32, s32, s32);
extern "C" void target_0203b2e8(void *);
extern "C" void target_0203b350(void *, void *);
extern "C" void target_0203b55c(void *, u8 *, s32);
extern "C" void target_0203cd4c(void *, s32);
extern "C" void target_02043688(void *);
extern "C" void target_02043aa0(void *, s32);
extern "C" void target_02043ae4(void *, s32);
extern "C" void target_021df3d4(void *);
extern "C" void target_021e0dd8(void *);
extern "C" void target_021e1070(void *);
extern "C" void target_021e1110(void *, M2C_UNK *);


struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void ov006_021deaa4_usa_embedded_dispatch(void *arg0) {
    if (((u32) (M2C_FIELD(&target_021a2b3c, u8 *, 5) << 0x1E) >> 0x1F) != 0) {
        M2C_FIELD(arg0, s32 *, 0x11BEC) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x11BEC) = (s32) (M2C_FIELD(arg0, s32 *, 0x11BEC) + 1);
    target_020437b0(((u8 *)arg0) + 0x23E8);
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    target_02018410(((u8 *)arg0) + 0x10B88);
}