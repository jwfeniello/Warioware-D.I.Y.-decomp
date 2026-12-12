/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeField10_021e0db4 ov006_021e0db4_usa_m2c
#define CallReleaseSceneResources_021df3d4 ov006_021deb2c_usa_m2c
#define OpenSceneAndActivate ov006_021df690_usa_m2c
#define HideTransferPromptControlsThunk_021e0ab4 ov006_021e0ab4_usa_m2c
#define InitProfileSubScene ov006_021dff00_usa_m2c
#define InitProfileMenuScene ov006_021df664_usa_m2c
#define SetSpriteFieldA4Zero ov006_021e0dc4_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSceneDirtyFlag target_020022b0
#define SetSpriteFieldA4 target_020022bc
#define HideTransferPromptControls target_020387d4
#define ReleaseSceneResources_021df3d4 target_021df3d4
#define StartFadeSetCursorAndResetSound_021e0d4c target_021e0d4c
#define SelectProfileMenuItem target_021e0e64
#define ShowProfileSettingsEntry target_021e0f88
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


 SetSceneDirtyFlag();
 SetSpriteFieldA4();
 ActivateButtonAndPlaySound();
 HideTransferPromptControls();
 ReleaseSceneResources_021df3d4();
 StartFadeSetCursorAndResetSound_021e0d4c();
 SelectProfileMenuItem();
 ShowProfileSettingsEntry();

void FreeField10_021e0db4(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void CallReleaseSceneResources_021df3d4(void) {
    ReleaseSceneResources_021df3d4();
}

void OpenSceneAndActivate(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    StartFadeSetCursorAndResetSound_021e0d4c(arg0, 0);
}

void HideTransferPromptControlsThunk_021e0ab4(void) {
    HideTransferPromptControls();
}

void InitProfileSubScene(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    ShowProfileSettingsEntry(arg0, (s32) M2C_FIELD(arg1, u8 *, 0xBC));
}

void InitProfileMenuScene(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    SelectProfileMenuItem(arg0, (s32) M2C_FIELD(arg1, u8 *, 0xBC));
}

void SetSpriteFieldA4Zero(void *arg0) {
    SetSpriteFieldA4(M2C_FIELD(arg0, s32 *, 0x10), 0);
}

