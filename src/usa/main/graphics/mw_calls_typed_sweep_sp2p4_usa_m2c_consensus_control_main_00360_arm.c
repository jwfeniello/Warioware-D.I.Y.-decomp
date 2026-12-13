/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MeasureMessageGlyph main_0200b7d4_usa_m2c_consensus_control_sweep_sp2p4_default_last_19
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void MeasureMessageGlyph(s8 arg0, void *arg1) {
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r2;

    if (arg0 != 0x1A) {
        return;
    }
    temp_r2 = M2C_FIELD(arg1, void **, 0x10);
    M2C_FIELD(arg1, void **, 0x10) = (void *) ((temp_r2 + M2C_FIELD(temp_r2, u8 *, 0)) - 1);
    temp_r0 = M2C_FIELD(temp_r2, u8 *, 1);
    switch (temp_r0) {
    case 0xFE:
        return;
    case 0xFF:
        if (M2C_FIELD(temp_r2, u8 *, 2) != 0) {
            return;
        }
        temp_r0_2 = M2C_FIELD(temp_r2, u8 *, 4);
        switch (temp_r0_2) {
        case 0:
            M2C_FIELD(arg1, s32 *, 0x1C) = 1;
            return;
        case 1:
            M2C_FIELD(arg1, s32 *, 0x1C) = 2;
            return;
        case 2:
            M2C_FIELD(arg1, s32 *, 0x1C) = 3;
            return;
        case 3:
            M2C_FIELD(arg1, s32 *, 0x1C) = 4;
            return;
        case 4:
            M2C_FIELD(arg1, s32 *, 0x1C) = 5;
            return;
        case 5:
            M2C_FIELD(arg1, s32 *, 0x1C) = 6;
            return;
        case 6:
            M2C_FIELD(arg1, s32 *, 0x1C) = 7;
            return;
        case 7:
            M2C_FIELD(arg1, s32 *, 0x1C) = 8;
            return;
        default:
            return;
        }
        break;
    }
}

