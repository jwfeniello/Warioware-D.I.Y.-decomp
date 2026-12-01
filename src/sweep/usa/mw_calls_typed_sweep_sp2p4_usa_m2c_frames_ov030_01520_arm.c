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
extern s32 target_02243e04();

s32 ov030_02243f9c_usa_m2c_sweep_sp2p4_frame_8(void *arg0) {
    struct {
        u16 sp0;
        u16 sp2;
        s16 sp4;
        s16 sp6;
    } frame;





    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    frame.sp0 = M2C_FIELD(arg0, u16 *, 0);
    frame.sp2 = M2C_FIELD(arg0, u16 *, 2);
    frame.sp4 = M2C_FIELD(arg0, u16 *, 0) + M2C_FIELD(arg0, u16 *, 4);
    frame.sp6 = M2C_FIELD(arg0, u16 *, 2) + M2C_FIELD(arg0, u16 *, 6);
    return target_02243e04(&frame.sp0);
}

