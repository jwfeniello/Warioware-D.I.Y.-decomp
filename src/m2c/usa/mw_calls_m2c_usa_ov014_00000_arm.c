/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneWithArgs_021dfdac ov014_021dfdac_usa_m2c
#define CallReleaseSceneResources_021dfc24 ov014_021dee10_usa_m2c
#define FadeInScreen_021def28 ov014_021def28_usa_m2c
#define FadeOutScreen_021def00 ov014_021def00_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseSceneResources_021dfc24 target_021dfc24
#define ShowRecordConfirmation target_021e0084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 MoveWidgetToAbsolutePositionAlt();
 ActivateButtonAndPlaySound();
 ReleaseSceneResources_021dfc24();
 ShowRecordConfirmation();

void InitSceneWithArgs_021dfdac(void *arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    ShowRecordConfirmation(arg0, arg1);
}

void CallReleaseSceneResources_021dfc24(void) {
    ReleaseSceneResources_021dfc24();
}

void FadeInScreen_021def28(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x5F54, 0, 0, 8, 4);
}

void FadeOutScreen_021def00(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x5F54, 0, -0x20, 8, 4);
}

