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

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK target_021cba24;
extern "C" M2C_UNK target_02204a00(...);
extern "C" M2C_UNK target_022051ac(...);
extern "C" M2C_UNK target_022053a8(...);
extern "C" M2C_UNK target_02205460(...);
extern "C" s32 target_02031554(...);
extern "C" s32 target_020315f8(...);

extern "C" void ov019_021f0848_eur_native_null(void *arg0, void *arg1) {
    s32 temp_r0;

    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg1, Callback *, 0x5C) = 0;
    M2C_FIELD(arg1, Callback *, 0xB4) = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    switch (temp_r0) {
    case 0x1:
        if (target_02031554(M2C_FIELD(&target_021cba24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B76C)) != 0) {
            target_02204a00(arg0);
            target_022053a8(arg0, static_cast<Callback>(0));
            return;
        }
        target_02205460(arg0, static_cast<Callback>(0));
        return;
    case 0x40:
        if (target_020315f8(M2C_FIELD(&target_021cba24, s32 *, 0xB2C), M2C_FIELD(arg0, s32 *, 0x2B76C)) != 0) {
            target_022051ac(arg0);
            return;
        }
        target_02205460(arg0, static_cast<Callback>(0));
        return;
    }
}

