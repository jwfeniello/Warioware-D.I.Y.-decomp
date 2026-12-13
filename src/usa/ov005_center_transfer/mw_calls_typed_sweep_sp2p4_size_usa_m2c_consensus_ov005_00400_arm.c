/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferRecordLength ov005_021f0cb0_usa_m2c_consensus_sweep_sp2p4_natural_s
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern void *target_021a2b90;

void SetTransferRecordLength(s32 arg0, s32 arg1, s32 arg2) {
    M2C_FIELD((target_021a2b90 + arg1), s8 *, 0x1A60) = 0;
    if (arg2 > 0x30) {
        M2C_FIELD((target_021a2b90 + (arg1 * 4)), s32 *, 0x1A58) = 0;
        return;
    }
    M2C_FIELD((target_021a2b90 + (arg1 * 4)), s32 *, 0x1A58) = arg2;
}

