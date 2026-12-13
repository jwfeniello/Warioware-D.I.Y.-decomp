/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveTransferPromptCursor ov005_022026f8_usa_m2c_abi_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK SetControlVisibility();
M2C_UNK SetControlPositionAndRefresh();
M2C_UNK MoveWidgetToAbsolutePositionAlt();

void MoveTransferPromptCursor(void *arg0, void *arg1, s32 arg2) {
    s32 temp_r4;

    if (arg1 != NULL) {
        temp_r4 = (arg2 * 0x170) + (((void *)arg0) + 0x27EC0);
        if (((u32) (M2C_FIELD(temp_r4, u8 *, 0x20) << 0x1C) >> 0x1F) == 0) {
            SetControlPositionAndRefresh(temp_r4, M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg1, s16 *, 0x16));
            SetControlVisibility(temp_r4, 1);
            return;
        }
        MoveWidgetToAbsolutePositionAlt(temp_r4, M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg1, s16 *, 0x16), 8, 4);
    }
}

