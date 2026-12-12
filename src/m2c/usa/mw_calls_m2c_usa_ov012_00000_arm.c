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

