/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

 target_02226bd1();

void ov030_02226c20_usa_m2c_sweep_sp2p4_byte(u16 *arg0, s32 *arg1, s32 *arg2) {
    u32 sp0;
    u16 temp_r2;
    u32 temp_r5;

    temp_r5 = ((void *)arg0) + 8;
    sp0 = temp_r5;
    temp_r2 = *arg0;
    target_02226bd1(&sp0, temp_r5 + (u16) ((u8) ((s32) temp_r2 >> 8) | (0xFF00 & (temp_r2 << 8))), arg1, arg2);
}

