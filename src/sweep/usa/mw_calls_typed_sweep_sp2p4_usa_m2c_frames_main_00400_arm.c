/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushAnimationKeyframe main_0200d7bc_usa_m2c_sweep_sp2p4_frame_c
#define VectorPushBack target_0200d4f0
/* NAMES END */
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
extern s32 VectorPushBack();

void PushAnimationKeyframe(void *arg0, u16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5, u8 arg6, s16 arg7) {
    struct {
        u16 sp0;
        s16 sp2;
        s16 sp4;
        s16 sp6;
        s16 sp8;
        u8 spA;
        u8 spB;
    } frame;








    frame.sp2 = arg2;
    frame.sp4 = arg3;
    frame.sp6 = arg4;
    frame.spA = arg5;
    frame.sp8 = arg7;
    frame.spB = arg6;
    frame.sp0 = arg1;
    if (M2C_FIELD(arg0, s32 *, 0x24) == 0) {
        M2C_FIELD(arg0, s16 *, 0x14) = arg3;
        M2C_FIELD(arg0, s16 *, 0x16) = arg4;
    }
    VectorPushBack(arg0 + 0x20, &frame.sp0);
}

