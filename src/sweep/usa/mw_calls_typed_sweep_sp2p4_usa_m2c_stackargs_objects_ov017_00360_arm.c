/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetFrameEditorAnimation ov017_021fefd0_usa_m2c_stackargs_objects_sweep_sp2p4_args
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
extern M2C_UNK target_020bfc00;
u32 SeekControlAnimationToEnd();
void SetAnimationCallback();
void SetControlPositionAndRefresh();
void MoveWidgetToAbsolutePositionAlt();

void SetFrameEditorAnimation(void *arg0, s32 arg1, s32 arg2) {
    u8 outgoing_0;

    if (arg1 != 0) {
        SetControlPositionAndRefresh(arg0 + 0x9B10, 0, 0);
        outgoing_0 = 4;
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x9B10, 0x48, 0, 8U, outgoing_0);
        SeekControlAnimationToEnd(arg0 + 0x9B10);
    }
    SetAnimationCallback(arg0 + 0x9B10, arg2, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

