/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveWidgetPositionAndReset main_0200ee98_usa_m2c_sweep_sp2p4_byte
#define SnapWidgetToAbsolutePosition main_0200ef04_usa_m2c_sweep_sp2p4_byte
#define MoveWidgetToAbsolutePositionAlt main_0200f084_usa_m2c_sweep_sp2p4_byte
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define SetMotionOffset target_0200e560
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 PushShownMotionKeyframe();
 ClearMotion();
 SetMotionOffset();
s16 GetAbsoluteX();
s16 GetAbsoluteY();

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_180_1_arm.c. */
void SaveWidgetPositionAndReset(void *arg0) {
    s16 temp_r4;

    temp_r4 = GetAbsoluteY();
    M2C_FIELD(arg0, s16 *, 0x14) = GetAbsoluteX(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_r4;
    SetMotionOffset(arg0, 0, 0);
    ClearMotion(((void *)arg0) + 0x24);
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_180_1_arm.c. */
void SnapWidgetToAbsolutePosition(void *arg0) {
    s16 temp_r4;

    temp_r4 = GetAbsoluteX();
    SetMotionOffset(arg0, temp_r4, GetAbsoluteY(arg0));
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    ClearMotion(((void *)arg0) + 0x24);
}

void MoveWidgetToAbsolutePositionAlt(void *arg0, s16 arg1, s32 arg2, u16 arg3, u8 arg4) {
    s16 temp_r8;
    s16 temp_r9;

    temp_r9 = GetAbsoluteX();
    temp_r8 = GetAbsoluteY(arg0);
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    SetMotionOffset(arg0, temp_r9, temp_r8);
    ClearMotion(((void *)arg0) + 0x24);
    PushShownMotionKeyframe(((void *)arg0) + 0x24, 0U, -1, temp_r9, (s32) temp_r8, (s32) arg4);
    PushShownMotionKeyframe(((void *)arg0) + 0x24, arg3, -1, arg1, arg2, 0);
    PushShownMotionKeyframe(((void *)arg0) + 0x24, (u16) (arg3 + 1), -1, arg1, arg2, 0);
}

