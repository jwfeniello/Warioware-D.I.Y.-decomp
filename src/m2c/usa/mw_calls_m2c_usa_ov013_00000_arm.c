/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSaveDataAndExit ov013_021e1398_usa_m2c
#define CallReleaseSceneResources_021dffd4 ov013_021df034_usa_m2c
#define CopyFromSaveDataBuffer target_0202b2ec
#define HideTransferPromptControls target_020387d4
#define ReleaseSceneResources_021dffd4 target_021dffd4
#define ShowSaveRestorePrompt target_021e13d8
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyFromSaveDataBuffer();
 HideTransferPromptControls();
 ReleaseSceneResources_021dffd4();
 ShowSaveRestorePrompt();
extern M2C_UNK target_0219f010;
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021b5d24;

void RestoreSaveDataAndExit(void *arg0) {
    HideTransferPromptControls();
    ShowSaveRestorePrompt(arg0);
    CopyFromSaveDataBuffer(&gSaveManager, &target_021b5d24, 1);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void CallReleaseSceneResources_021dffd4(void) {
    ReleaseSceneResources_021dffd4();
}

