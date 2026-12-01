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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_01ff8724();
M2C_UNK target_02005b70();
M2C_UNK target_02009ec8();
M2C_UNK target_0200aa2c();
M2C_UNK target_0200cd04();
M2C_UNK target_02011758();
M2C_UNK target_020118bc();
s32 target_0200aa84();

void ov017_021f1524_usa_m2c_sweep_sp2p4_frame_170(void *arg0, M2C_UNK arg1) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[32];
        M2C_UNK sp24;
        u8 pad_28[152];
        M2C_UNK spC0;
        u8 pad_c4[4];
        s16 spC8;
        u8 pad_ca[166];
    } frame;





    target_02011758(&frame.sp0);
    target_020118bc(&frame.sp0, M2C_FIELD(arg0, s32 *, 0x24D0), M2C_FIELD(arg0, s32 *, 0x24D4), 0);
    target_0200aa2c(&frame.spC8, 0x47);
    target_01ff8724(arg0 + 0x2574, arg1, target_0200aa84(&frame.spC8) << 7);
    target_02009ec8(&frame.spC8);
    target_02005b70(&frame.spC0);
    target_0200cd04(&frame.sp24);
}

