/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __FindExceptionTable main_020b6768_usa_m2c_sweep_cw12_natural
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 __FindExceptionTable(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = 0x020B6A28;
    M2C_FIELD(arg0, s32 *, 0x10) = 0x020B6F98;
    return 1;
}

