/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetUtf8SequenceLength main_020011ec_usa_m2c_stackargs_sweep_sp2p4_natural
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

s32 GetUtf8SequenceLength(u8 *arg0) {
    u8 temp_r0;

    if (arg0 == NULL) {
        return 0;
    }
    temp_r0 = *arg0;
    if (temp_r0 == 0) {
        return 0;
    }
    if ((u32) temp_r0 <= 0x7FU) {
        return 1;
    }
    if ((u32) temp_r0 <= 0xDFU) {
        return 2;
    }
    if ((u32) temp_r0 <= 0xEFU) {
        return 3;
    }
    if ((u32) temp_r0 <= 0xF7U) {
        return 4;
    }
    if ((u32) temp_r0 <= 0xFBU) {
        return 5;
    }
    return 6;
}

