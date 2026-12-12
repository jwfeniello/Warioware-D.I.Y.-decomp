/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGraphicsToolPaletteOffset ov017_021f5de8_usa_m2c_consensus_control_sweep_sp2p4_default_last_4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern u32 target_021a2c94;

s32 GetGraphicsToolPaletteOffset(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        return 0;
    }
    switch (target_021a2c94) {
    case 0:
        return 0xE;
    case 1:
        return 0;
    case 2:
        return 0xE;
    case 3:
        return 0xE;
    case 4:
        return 0;
    case 5:
        return 0xE;
    default:
        return 0;
    }
}

