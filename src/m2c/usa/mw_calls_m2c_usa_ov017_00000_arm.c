/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallDestroySceneWidgetResources ov017_021e46b0_usa_m2c
#define ClampInt_021e4664 ov017_021e4664_usa_m2c
#define ShowPrompt_021e7c58 ov017_021e7c58_usa_m2c
#define ResetSpriteAt8F28 ov017_021e48ac_usa_m2c
#define FadeOutScreen_021e46d4 ov017_021e46d4_usa_m2c
#define FadeInScreen_021e46fc ov017_021e46fc_usa_m2c
#define IsSceneModeInRange3To5 ov017_021e3080_usa_m2c
#define ClampS8_021e4680 ov017_021e4680_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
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


 MoveWidgetToAbsolutePositionAlt();
 SetEntryAnimation();
 DestroySceneWidgetResources();
 ActivateButtonAndPlaySound();
extern u32 target_021a2c94;

void CallDestroySceneWidgetResources(void) {
    DestroySceneWidgetResources();
}

void ClampInt_021e4664(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void ShowPrompt_021e7c58(M2C_UNK arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
}

void ResetSpriteAt8F28(s32 arg0) {
    SetEntryAnimation(arg0 + 0x8F28, 0, 0);
}

void FadeOutScreen_021e46d4(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xE5A8, 0, -0x20, 8, 4);
}

void FadeInScreen_021e46fc(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xE5A8, 0, 0, 8, 4);
}

s32 IsSceneModeInRange3To5(void) {
    if ((u32) (target_021a2c94 - 3) <= 2U) {
        return 1;
    }
    return 0;
}

void ClampS8_021e4680(s8 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = (s8) arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = (s8) arg2;
    }
}

