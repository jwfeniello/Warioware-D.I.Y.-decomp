/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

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

