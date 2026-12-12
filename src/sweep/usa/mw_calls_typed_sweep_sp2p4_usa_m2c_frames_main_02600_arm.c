/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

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

