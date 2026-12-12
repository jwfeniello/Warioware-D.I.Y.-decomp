/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlOffsetX main_0200f520_usa_m2c
#define EnableButtonAndRefresh main_0200e47c_usa_m2c
#define IsPointPairDifferent main_0200e7ac_usa_m2c
#define SetAnimationActive main_0200ee2c_usa_m2c
#define MoveControlToControl main_0200ef78_usa_m2c
#define SetControlPositionNegY main_0200f350_usa_m2c
#define StartSlideInFromLeft main_0200f3b4_usa_m2c
#define GetTouchHistoryEntry target_02005950
#define SetControlPositionFromAbsolute target_0200f2cc
#define SeekControlAnimationToEnd target_0200e360
#define InvokeAnimEndCallback target_0200e960
#define NotifyAnimationEnd target_0200e9b4
#define SetControlPositionAndRefresh target_0200ef44
#define UpdateWidgetScrollYMotion target_0200f3f0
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


 SeekControlAnimationToEnd();
 InvokeAnimEndCallback();
 NotifyAnimationEnd();
 SetControlPositionAndRefresh();
 SetControlPositionFromAbsolute();
 UpdateWidgetScrollYMotion();
s16 GetAbsoluteX();
s16 GetAbsoluteY();
u16 * GetTouchHistoryEntry();

void SetControlOffsetX(void *arg0, s16 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, arg1, 0);
}

void EnableButtonAndRefresh(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x48) == 0) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2C) & ~1) | 1);
    SeekControlAnimationToEnd();
}

s32 IsPointPairDifferent(M2C_UNK *arg0, s32 arg1) {
    s32 var_r4;
    u16 *temp_r7;
    u16 *temp_r7_2;

    var_r4 = 1;
    temp_r7 = GetTouchHistoryEntry();
    if ((*temp_r7 - *GetTouchHistoryEntry(arg0, arg1 + 1)) == 0) {
        temp_r7_2 = GetTouchHistoryEntry(arg0, arg1);
        if ((M2C_FIELD(temp_r7_2, u16 *, 2) - M2C_FIELD(GetTouchHistoryEntry(arg0, arg1 + 1), u16 *, 2)) == 0) {
            var_r4 = 0;
        }
    }
    return var_r4;
}

void SetAnimationActive(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2C) & ~1) | (arg1 & 1));
    if (arg1 != 0) {
        InvokeAnimEndCallback();
        return;
    }
    NotifyAnimationEnd();
}

void MoveControlToControl(void *arg0, void *arg1) {
    s16 temp_r4;

    temp_r4 = GetAbsoluteX(arg1);
    SetControlPositionAndRefresh(arg0, temp_r4, GetAbsoluteY(arg1));
}

void SetControlPositionNegY(void *arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    SetControlPositionFromAbsolute(arg0, 0, (s16) (0 - arg1), arg2, arg3, arg4, arg5);
}

void StartSlideInFromLeft(void *arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5) {
    SetControlPositionFromAbsolute(arg0, (s16) (0 - arg1), 0, arg2, arg3, arg4, arg5);
}

