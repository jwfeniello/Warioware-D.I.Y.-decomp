/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSceneResources_021e18f4 ov012_021dfd40_usa_m2c
#define FadeInScreen_021e0028 ov012_021e0028_usa_m2c
#define FadeOutScreen_021e0000 ov012_021e0000_usa_m2c
#define InitPanelScene ov012_021e1abc_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseSceneResources_021e18f4 target_021e18f4
#define SetupPanelState_021e61e0 target_021e61e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 MoveWidgetToAbsolutePositionAlt();
 ActivateButtonAndPlaySound();
 ReleaseSceneResources_021e18f4();
 SetupPanelState_021e61e0();

void CallReleaseSceneResources_021e18f4(void) {
    ReleaseSceneResources_021e18f4();
}

void FadeInScreen_021e0028(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x8FC4, 0, 0, 8, 4);
}

void FadeOutScreen_021e0000(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x8FC4, 0, -0x20, 8, 4);
}

void InitPanelScene(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    SetupPanelState_021e61e0(arg0);
}

