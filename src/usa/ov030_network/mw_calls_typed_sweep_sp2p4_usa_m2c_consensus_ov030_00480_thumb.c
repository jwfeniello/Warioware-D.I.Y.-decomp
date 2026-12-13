/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

void MemCopyAsm(void *, u32, u32);

void ov030_02224ea4_usa_m2c_consensus_sweep_sp2p4_natural(u8 *arg0, u8 *arg1, s32 arg2) {
    MemCopyAsm(arg1, (u32) arg0, (u32) arg2);
}

