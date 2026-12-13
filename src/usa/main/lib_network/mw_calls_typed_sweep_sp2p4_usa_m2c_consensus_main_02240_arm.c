/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyBytes target_020a8c44
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 target_020530fc(s32 *);
void MemCopyBytes(s8 *, s8 *, s32);

void main_02053140_usa_m2c_consensus_sweep_sp2p4_byte(s32 *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    MemCopyBytes(((void *)arg0) + 4 + ((4 - (arg2 & 3)) & 3), (s8 *) arg1, arg2);
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((u32) (arg2 + 3) >> 2);
    target_020530fc(arg0);
}

