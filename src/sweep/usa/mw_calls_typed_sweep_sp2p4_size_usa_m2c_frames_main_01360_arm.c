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
M2C_UNK target_01ff842c();
M2C_UNK target_01ff84c8();
M2C_UNK target_01ff8ab0();
M2C_UNK target_01ff8bc4();
s32 target_02030fec();
s32 target_02031498();

void main_0202cf38_usa_m2c_sweep_sp2p4_frame_38_s(s32 arg0, void *arg1, s32 arg2, M2C_UNK arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct {
        M2C_UNK sp10;
        u8 pad_14[36];
    } frame;

    s32 temp_r0;
    s32 temp_r6;

    temp_r6 = (target_02030fec(arg0, arg2) + 1) * 2;
    temp_r0 = target_02031498(arg0, arg2, arg3, arg4);
    if (temp_r0 != 0) {
        target_01ff81c4(&frame.sp10);
        target_01ff82f0(&frame.sp10, temp_r6, temp_r6);
        target_01ff8bc4(&frame.sp10, temp_r0);
        target_01ff84c8(&frame.sp10, arg5, arg6, M2C_FIELD(arg1, s32 *, 0xC) * 8, M2C_FIELD(arg1, s32 *, 0x10) * 8, arg1, 0, 0);
        target_01ff8ab0(&frame.sp10, temp_r0);
        target_01ff81fc(&frame.sp10);
    }
}

void main_0202cfec_usa_m2c_sweep_sp2p4_frame_30_s(s32 arg0, s32 arg1, M2C_UNK arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    struct {
        M2C_UNK sp8;
        u8 pad_c[36];
    } frame;

    s32 temp_r0;
    s32 temp_r5;

    temp_r5 = (target_02030fec() + 1) * 2;
    temp_r0 = target_02031498(arg0, arg1, arg2, arg3);
    if (temp_r0 != 0) {
        target_01ff81c4(&frame.sp8);
        target_01ff82f0(&frame.sp8, temp_r5, temp_r5);
        target_01ff8bc4(&frame.sp8, temp_r0);
        target_01ff842c(&frame.sp8, arg4, arg5, arg6, arg7, 0);
        target_01ff8ab0(&frame.sp8, temp_r0);
        target_01ff81fc(&frame.sp8);
    }
}

