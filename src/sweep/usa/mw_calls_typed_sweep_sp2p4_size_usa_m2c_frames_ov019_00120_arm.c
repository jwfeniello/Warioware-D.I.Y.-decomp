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
M2C_UNK target_01ff81c4();
M2C_UNK target_01ff81fc();
M2C_UNK target_01ff82f0();
M2C_UNK target_01ff8398();
extern M2C_UNK target_021cad24;
void * target_02030f50();
void target_021f1960();

void ov019_021f18cc_usa_m2c_sweep_sp2p4_frame_2c_s(s32 arg0) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[36];
    } frame;

    s32 var_r4;

    target_01ff81c4(&frame.sp4);
    target_01ff82f0(&frame.sp4, 4, 4);
    target_01ff8398(&frame.sp4, 0);
    var_r4 = 0;
    do {
        target_021f1960(arg0, &frame.sp4, var_r4, target_02030f50(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), var_r4), ((var_r4 + 1) * 0x170) + (arg0 + 0xAAD0));
        var_r4 += 1;
    } while (var_r4 < 0xF);
    target_01ff81fc(&frame.sp4);
}

