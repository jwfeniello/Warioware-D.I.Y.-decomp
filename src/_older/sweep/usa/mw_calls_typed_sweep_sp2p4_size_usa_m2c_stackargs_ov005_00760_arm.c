/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveTransferPromptCursor ov005_022026f8_usa_m2c_stackargs_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);

void MoveTransferPromptCursor(void *arg0, void *arg1, s32 arg2) {
    u8 outgoing_0;
    s32 temp_r4;

    if (arg1 != NULL) {
        temp_r4 = (arg2 * 0x170) + (s32) (((void *)arg0) + 0x27EC0);
        if (((u32) (M2C_FIELD(temp_r4, u8 *, 0x20) << 0x1C) >> 0x1F) == 0) {
            SetControlPositionAndRefresh((void *) temp_r4, M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg1, s16 *, 0x16));
            SetControlVisibility((void *) temp_r4, 1);
            return;
        }
        outgoing_0 = 4;
        MoveWidgetToAbsolutePositionAlt((void *) temp_r4, M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, outgoing_0);
    }
}

