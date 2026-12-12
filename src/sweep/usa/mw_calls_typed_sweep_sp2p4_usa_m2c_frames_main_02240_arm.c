/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyBytes target_020a8c44
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK MemCopyBytes();
extern s32 target_020530fc();

s32 main_02053184_usa_m2c_sweep_sp2p4_frame_104(s32 *arg0, s32 *arg1) {
    struct {
        s32 sp0;
        s32 sp4;
        u8 pad_8[252];
    } frame;

    MemCopyBytes(&frame.sp0, arg0, 0x104);
    target_020530fc(&frame.sp0);
    MemCopyBytes(arg1, &frame.sp4, frame.sp0 * 4);
    return 1;
}

