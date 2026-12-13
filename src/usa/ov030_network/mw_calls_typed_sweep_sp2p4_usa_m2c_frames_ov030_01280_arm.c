/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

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

