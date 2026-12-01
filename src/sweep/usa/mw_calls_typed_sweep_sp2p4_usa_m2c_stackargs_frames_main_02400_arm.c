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
s32 target_02056f1c(void *, M2C_UNK *, s32);
s32 target_02057324(void *);
s32 target_0205756c(void *);
s32 target_020576ac(void *, u8 *, s32 *);
void target_02057304(void *);
void target_020574bc(void *, u8 *, u8 *);

void main_0205c2c4_usa_m2c_stackargs_sweep_sp2p4_frame_408(void *arg0) {
    struct {
        s32 sp0;
        u8 sp4;
        u8 pad_5[1027];
    } frame;


    s32 temp_r0;

    if ((M2C_FIELD(arg0, s32 *, 0x198) == 0) && (M2C_FIELD(arg0, s32 (**)(void *, void *), 0x1A0)(arg0, arg0 + 0x190) == 3)) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
        return;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
        if (target_02057324(arg0) == 0) {
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
            return;
        }
        target_02057304(arg0 + 0x54);
        goto block_9;
    }
block_9:
    frame.sp0 = 0x401;
    temp_r0 = target_020576ac(arg0, &frame.sp4, &frame.sp0);
    if ((u32) (temp_r0 - 2) <= 1U) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
        return;
    }
    if (temp_r0 != 0) {
        return;
    }
    if (target_02056f1c(arg0 + 0xC0, (s32 *) &frame.sp4, frame.sp0) == 0) {
        return;
    }
    if (target_0205756c(arg0) == 0) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0x19C) == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 5;
    target_020574bc(arg0, NULL, NULL);
}

