/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveWidgetPositionAndReset main_0200ee98_usa_m2c_sweep_sp2p4_byte
#define SnapWidgetToAbsolutePosition main_0200ef04_usa_m2c_sweep_sp2p4_byte
#define MoveWidgetToAbsolutePositionAlt main_0200f084_usa_m2c_sweep_sp2p4_byte
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 StartWidgetMotionDefault();
 UpdateAnimationTimer();
 SetWidgetPosition();
s16 GetAbsoluteX();
s16 GetAbsoluteY();

void SaveWidgetPositionAndReset(void *arg0) {
    s16 temp_r4;

    temp_r4 = GetAbsoluteY();
    M2C_FIELD(arg0, s16 *, 0x14) = GetAbsoluteX(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_r4;
    SetWidgetPosition(arg0, 0, 0);
    UpdateAnimationTimer(((void *)arg0) + 0x24);
}

void SnapWidgetToAbsolutePosition(void *arg0) {
    s16 temp_r4;

    temp_r4 = GetAbsoluteX();
    SetWidgetPosition(arg0, temp_r4, GetAbsoluteY(arg0));
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    UpdateAnimationTimer(((void *)arg0) + 0x24);
}

void MoveWidgetToAbsolutePositionAlt(void *arg0, s16 arg1, s32 arg2, u16 arg3, u8 arg4) {
    s16 temp_r8;
    s16 temp_r9;

    temp_r9 = GetAbsoluteX();
    temp_r8 = GetAbsoluteY(arg0);
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s16 *, 0x16) = 0;
    SetWidgetPosition(arg0, temp_r9, temp_r8);
    UpdateAnimationTimer(((void *)arg0) + 0x24);
    StartWidgetMotionDefault(((void *)arg0) + 0x24, 0U, -1, temp_r9, (s32) temp_r8, (s32) arg4);
    StartWidgetMotionDefault(((void *)arg0) + 0x24, arg3, -1, arg1, arg2, 0);
    StartWidgetMotionDefault(((void *)arg0) + 0x24, (u16) (arg3 + 1), -1, arg1, arg2, 0);
}

