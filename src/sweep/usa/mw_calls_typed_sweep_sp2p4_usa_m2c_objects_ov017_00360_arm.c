/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFrameEditorPanelCallback ov017_021ff044_usa_m2c_objects_sweep_sp2p4_args
#define SeekControlAnimationToEnd target_0200e360
#define SetAnimationCallback target_0200ee5c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SeekControlAnimationToEnd();
M2C_UNK SetAnimationCallback();
M2C_UNK SetControlPositionAndRefresh();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
extern M2C_UNK target_020bfc00;

void SetFrameEditorPanelCallback(s32 arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3) {
    if (arg2 != 0) {
        SetControlPositionAndRefresh(arg0 + 0x9EC8, 0, arg1);
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x9EC8, 0x48, arg1, 8, 4);
        SeekControlAnimationToEnd(arg0 + 0x9EC8);
    }
    SetAnimationCallback(arg0 + 0x9EC8, arg3, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

