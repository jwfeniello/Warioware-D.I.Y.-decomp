/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallConfigureTransferCallbacksAndReset ov005_021e7a1c_usa_m2c
#define StartTransferPromptMode4 ov005_021e79d8_usa_m2c
#define InitTransferSceneControls ov005_021e71cc_usa_m2c
#define ResumeTransferSceneIfInactive ov005_021e76d0_usa_m2c
#define UpdateTransferSelectionPreviewControlsMode2 ov005_021e65fc_usa_m2c
#define CallConfigureSceneCallbacks_021e6860 ov005_021e7564_usa_m2c
#define ConfigureSceneCallbacks_021e6860 target_021e6860
#define UpdateTransferSelectionPreviewControls target_021e660c
#define ConfigureSceneCallbacks_021e67f0 target_021e67f0
#define ConfigureTransferCallbacksAndReset target_021e7a48
#define ConfigureTransferSceneLayers target_021fa5b0
#define StartTransferPromptAction target_021fc26c
#define ResetControlCallbackState target_021fce5c
#define RequestTransferChannelItem target_021ff748
#define IsTransferWidgetInactive target_02202b90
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


 UpdateTransferSelectionPreviewControls();
 ConfigureSceneCallbacks_021e67f0();
 ConfigureSceneCallbacks_021e6860();
 ConfigureTransferCallbacksAndReset();
 ConfigureTransferSceneLayers();
 StartTransferPromptAction();
 target_021fcbf4();
 ResetControlCallbackState();
 RequestTransferChannelItem();
extern M2C_UNK target_02205eb8;
extern M2C_UNK target_02205ef0;
s32 IsTransferWidgetInactive();

void CallConfigureTransferCallbacksAndReset(void) {
    ConfigureTransferCallbacksAndReset();
}

void StartTransferPromptMode4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x25DE) = 1;
    RequestTransferChannelItem(arg0, 4);
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
    StartTransferPromptAction(arg0, M2C_FIELD(&target_02205eb8, s32 *, 0), M2C_FIELD(&target_02205eb8, s32 *, 4));
}

void InitTransferSceneControls(void *arg0) {
    ConfigureTransferSceneLayers(arg0, 1);
    ResetControlCallbackState(arg0);
    target_021fcbf4(arg0, 0, M2C_FIELD(arg0, u8 *, 0x25AA), M2C_FIELD(arg0, s32 *, 0x25D0), M2C_FIELD(arg0, s32 *, 0x25D4));
    ConfigureSceneCallbacks_021e6860(arg0);
}

void ResumeTransferSceneIfInactive(void *arg0) {
    if (IsTransferWidgetInactive() == 0) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    ConfigureSceneCallbacks_021e67f0(arg0, M2C_FIELD(&target_02205ef0, s32 *, 0), M2C_FIELD(&target_02205ef0, s32 *, 4));
}

void UpdateTransferSelectionPreviewControlsMode2(void *arg0, s32 arg1) {
    UpdateTransferSelectionPreviewControls(arg0, arg1, 2);
}

void CallConfigureSceneCallbacks_021e6860(void) {
    ConfigureSceneCallbacks_021e6860();
}

