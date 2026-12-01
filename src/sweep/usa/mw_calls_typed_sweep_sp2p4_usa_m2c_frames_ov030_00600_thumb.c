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
extern s32 target_0222880d();
extern s32 target_02228835();
extern s32 target_022288ad();

void ov030_022291d0_usa_m2c_sweep_sp2p4_frame_58(M2C_UNK *arg0, M2C_UNK *arg1, u32 arg2) {
    struct {
        u32 sp0;
        u8 pad_4[84];
    } frame;


    target_0222880d(&frame.sp0);
    target_02228835(&frame.sp0, arg1, arg2);
    target_022288ad(arg0, &frame.sp0);
}

