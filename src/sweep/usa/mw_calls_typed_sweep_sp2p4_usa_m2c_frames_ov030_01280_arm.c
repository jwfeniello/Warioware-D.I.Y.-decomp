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
s32 target_02243e04();
s32 target_02243e8c();
void target_0223bfd4();

u32 ov030_0223befc_usa_m2c_sweep_sp2p4_frame_8(void) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[4];
    } frame;

    u32 var_r5;

    target_0223bfd4(1U, &frame.sp0);
    if (target_02243e8c(&frame.sp0) != 0) {
        return 1U;
    }
    var_r5 = 2;
loop_3:
    target_0223bfd4(var_r5, &frame.sp0);
    if (target_02243e8c(&frame.sp0) != 0) {
        return var_r5;
    }
    var_r5 += 1;
    if ((s32) var_r5 > 3) {
        target_0223bfd4(4U, &frame.sp0);
        if (target_02243e04(&frame.sp0) != 0) {
            return 4U;
        }
        return 0U;
    }
    goto loop_3;
}

