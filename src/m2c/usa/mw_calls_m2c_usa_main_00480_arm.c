/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBgScrollYAlt main_0200f7c8_usa_m2c
#define StartSlideInVertical main_0200f5a4_usa_m2c
#define IteratorNotEqual_0200ffa0 main_0200ffa0_usa_m2c
#define SetWidgetPositionX main_0200f5e0_usa_m2c
#define SetKeyboardOffsetX main_0200f790_usa_m2c
#define ComparePriorityGreater main_02010044_usa_m2c
#define SetPositionRelativeToAbsolute main_0200fd44_usa_m2c
#define SetWidgetPositionY main_0200f610_usa_m2c
#define SetBgScrollY main_0200f580_usa_m2c
#define StartSlideInDiagonal main_0200f640_usa_m2c
#define SetControlOffsetYAndRefresh main_0200f67c_usa_m2c
#define UpdateWidgetScrollYMotion target_0200f3f0
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define UpdateWidgetScrollYMotionAlt target_0200f6b4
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


 ClearFlagAndRefresh_0200d49c();
 UpdateWidgetScrollYMotion();
 UpdateWidgetScrollYMotionAlt();
s32 GetAbsoluteX();
s32 GetAbsoluteY();

void SetBgScrollYAlt(void *arg0, s32 arg1) {
    UpdateWidgetScrollYMotionAlt(arg0, 0, 0, (s16) (0 - arg1), 0);
}

void StartSlideInVertical(s32 arg0, s32 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, 0, (s32) (s16) (0 - arg1));
    ClearFlagAndRefresh_0200d49c(arg0 + 0x24);
}

u32 IteratorNotEqual_0200ffa0(M2C_UNK *arg0, M2C_UNK *arg1) {
    if (M2C_FIELD(arg0, s32 *, 4) != M2C_FIELD(arg1, s32 *, 4)) {
        return 1U;
    }
    return 0U;
}

void SetWidgetPositionX(s32 arg0, s16 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, arg1, 0);
    ClearFlagAndRefresh_0200d49c(arg0 + 0x24);
}

void SetKeyboardOffsetX(void *arg0, s16 arg1) {
    UpdateWidgetScrollYMotionAlt(arg0, 0, 0, arg1, 0);
}

s32 ComparePriorityGreater(void *arg0, void *arg1) {
    if ((u32) M2C_FIELD(arg0, u8 *, 0x18) > (u32) M2C_FIELD(arg1, u8 *, 0x18)) {
        return 1;
    }
    return 0;
}

void SetPositionRelativeToAbsolute(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 8);
    if (arg1 != 0) {
        if (temp_r0 != 0) {
            return;
        }
        M2C_FIELD(arg0, s16 *, 0x14) = (s16) (M2C_FIELD(arg0, s16 *, 0x14) + (s16) (0 - GetAbsoluteX(arg1)));
        M2C_FIELD(arg0, s16 *, 0x16) = (s16) (M2C_FIELD(arg0, s16 *, 0x16) + (s16) (0 - GetAbsoluteY(arg1)));
        M2C_FIELD(arg0, s32 *, 8) = arg1;
        return;
    }
    if (temp_r0 == 0) {
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x14) = (s16) (M2C_FIELD(arg0, s16 *, 0x14) + GetAbsoluteX());
    M2C_FIELD(arg0, s16 *, 0x16) = (s16) (M2C_FIELD(arg0, s16 *, 0x16) + GetAbsoluteY(M2C_FIELD(arg0, s32 *, 8)));
    M2C_FIELD(arg0, s32 *, 8) = 0;
}

void SetWidgetPositionY(s32 arg0, s32 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, 0, arg1);
    ClearFlagAndRefresh_0200d49c(arg0 + 0x24);
}

void SetBgScrollY(s32 arg0, s32 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, (s16) (0 - arg1), 0);
}

void StartSlideInDiagonal(s32 arg0, s32 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, (s16) (0 - arg1), arg1);
    ClearFlagAndRefresh_0200d49c(arg0 + 0x24);
}

void SetControlOffsetYAndRefresh(s32 arg0, s32 arg1) {
    UpdateWidgetScrollYMotion(arg0, 0, 0, (s16) (0 - arg1), 0);
    ClearFlagAndRefresh_0200d49c(arg0 + 0x24);
}

