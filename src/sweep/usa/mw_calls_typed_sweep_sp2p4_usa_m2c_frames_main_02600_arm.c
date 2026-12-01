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
M2C_UNK target_02092cbc();
extern M2C_UNK target_020c5ae8;
extern M2C_UNK target_020c5af0;
extern s32 target_0206b25c();
extern s32 target_0206b28c();
extern s32 target_0206b2bc();
extern s32 target_0206b394();

void main_0206b3f0_usa_m2c_sweep_sp2p4_frame_44(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), M2C_UNK arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;


    target_02092cbc(&frame.sp4, &target_020c5ae8, arg1, target_0206b25c(arg0, arg4));
    target_0206b2bc(arg0, &frame.sp4, arg2, arg3, arg4);
}

void main_0206b4ac_usa_m2c_sweep_sp2p4_frame_44(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), s32 *arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;


    target_02092cbc(&frame.sp4, &target_020c5ae8, arg1, target_0206b25c(arg0, arg4));
    target_0206b394(arg0, &frame.sp4, arg2, arg3, arg4);
}

void main_0206b508_usa_m2c_sweep_sp2p4_frame_44(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), M2C_UNK arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;


    target_02092cbc(&frame.sp4, &target_020c5af0, arg1, target_0206b28c(arg0, arg4));
    target_0206b2bc(arg0, &frame.sp4, arg2, arg3, arg4);
}

void main_0206b5c4_usa_m2c_sweep_sp2p4_frame_44(void *arg0, M2C_UNK arg1, s32 *(*arg2)(s32, M2C_UNK * unused3, s32 *), s32 *arg3, u32 arg4) {
    struct {
        M2C_UNK sp4;
        u8 pad_8[60];
    } frame;


    target_02092cbc(&frame.sp4, &target_020c5af0, arg1, target_0206b28c(arg0, arg4));
    target_0206b394(arg0, &frame.sp4, arg2, arg3, arg4);
}

