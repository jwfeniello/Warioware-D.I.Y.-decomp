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
extern "C" M2C_UNK * target_020263a8(void);
extern "C" M2C_UNK * target_020263b8(void);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e1454;
extern M2C_UNK target_021e145c;
extern M2C_UNK target_021e1464;
extern M2C_UNK target_021e2180;
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
extern M2C_UNK target_021e3468;
extern s32 target_021e2968;
extern s32 target_021e3368;
extern void *target_021cb850;
extern "C" s32 target_02005b70(void *);
extern "C" s32 target_020060e8(void *, s32);
extern "C" s32 target_02012898(void *);
extern "C" s32 target_0202645c(void);
extern "C" s32 target_0203465c(s32, s32);
extern "C" s32 target_020346b8(s32, s32);
extern "C" s32 target_0208e9f8(s32, s32, s32, s32, s32, s32);
extern "C" s32 target_020b3f68(s32, s32);
extern "C" s32 target_021e1174(s32);
extern "C" u16 * target_020059b4(void *);
extern "C" u16 target_02034698(s32, s32);
extern "C" u16 target_0208fa18(s32, s32);
extern "C" void * target_02005b54(void *);
extern "C" void * target_0200feb4(void *);
extern "C" void * target_02011758(void *);
extern "C" void * target_02011f90(void *);
extern "C" void * target_020346c0(void *);
extern "C" void * target_02035084(void *, void *);
extern "C" void target_0200138c(void *);
extern "C" void target_0200274c(void);
extern "C" void target_02005ba4(void *, s32);
extern "C" void target_020061c8(void *);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200f084(void *, s16, s32, u16, u8);
extern "C" void target_02011960(void *, s32, s32);
extern "C" void target_02012198(void *, s32, s32, s32, u8);
extern "C" void target_020346e8(void *, s32);
extern "C" void target_02035ad4(void);
extern "C" void target_02037bd4(void *, void *, u8, s32, s32);
extern "C" void target_0208c368(void **, s8);
extern "C" void target_0208c3b0(void **, s32, s32);
extern "C" void target_0208c3d0(void **, s32, s8);
extern "C" void target_0208c3f0(void **, u16);
extern "C" void target_020b5f70(void *, s32, s32, void *, void *);
extern "C" void target_021e04c4(void *, void *);
extern "C" void target_021e0990(void *);
extern "C" void target_021e0fd8(void);
extern "C" void target_021e1030(void *, s32);
extern "C" void target_021e1204(void *);
extern "C" void target_021e1280(void *);
extern "C" void target_021e1310(void *);


struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void ov027_021debac_usa_embedded_dispatch(void *arg0) {
    s32 var_r5;

    if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
        var_r5 = M2C_FIELD(&target_020c975c, s32 *, 4);
    } else {
        var_r5 = 0;
    }
    if ((var_r5 & 0x40) || (var_r5 & 0x400)) {
        target_021e04c4(arg0, ((u8 *)arg0) + 0x8D18);
    }
    if ((var_r5 & 0x80) || (var_r5 & 2)) {
        target_021e04c4(arg0, ((u8 *)arg0) + 0x9168);
    }
    if ((var_r5 & 0x10) || (var_r5 & 1)) {
        target_021e04c4(arg0, ((u8 *)arg0) + 0x8FF8);
    }
    if ((var_r5 & 0x20) || (var_r5 & 0x800)) {
        target_021e04c4(arg0, ((u8 *)arg0) + 0x8E88);
    }
    target_021e0990(arg0);
    target_021e1280(arg0);
    if (target_020263a8() != NULL) {
        target_020263b8();
        target_0200aa2c(((u8 *)arg0) + 0xCFA8, (s16) (0x126 - target_0202645c()));
    }
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
}