/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartEditorSpriteAnimation ov019_022035dc_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define GetEditorToolbarOffset target_02203634
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
s16 GetEditorToolbarOffset();
void SetAnimationCallback();
void MoveWidgetToAbsolutePositionAlt();

s32 StartEditorSpriteAnimation(s32 arg0) {
    u8 outgoing_0;
    s16 temp_r2;

    temp_r2 = GetEditorToolbarOffset((void *) arg0);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xD8D0, 0x100, (s32) temp_r2, 8U, outgoing_0);
    SetAnimationCallback(arg0 + 0xD8D0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    return 1;
}

