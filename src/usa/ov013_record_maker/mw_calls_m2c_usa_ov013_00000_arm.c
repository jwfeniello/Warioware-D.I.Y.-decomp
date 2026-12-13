/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSaveDataAndExit ov013_021e1398_usa_m2c
#define CallReleaseSceneResources_021dffd4 ov013_021df034_usa_m2c
#define CopyFromSaveDataBuffer target_0202b2ec
#define ReleaseSceneResources_021dffd4 target_021dffd4
#define FadeOutRecordHome target_021e13d8
#define CancelPromptWindow target_020387d4
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/record_home.h"

void CopyFromSaveDataBuffer(void *manager, void *buffer, int unknown);
void CancelPromptWindow(void);
void ReleaseSceneResources_021dffd4(void);
void FadeOutRecordHome(RecordHome *home);
extern unsigned char target_0219f010[];
extern int gSaveManager;
extern int target_021b5d24;

/* Runs when the saving window of "Save?" before quitting is done
 * (HOME_HANDLER_SAVED_LEAVE): hides the window, fades the screen out to
 * leave it (FadeOutRecordHome), calls CopyFromSaveDataBuffer with
 * data_021b5d24 and clears the busy flag. */
void RestoreSaveDataAndExit(RecordHome *home) {
    CancelPromptWindow();
    FadeOutRecordHome(home);
    CopyFromSaveDataBuffer(&gSaveManager, &target_021b5d24, 1);
    target_0219f010[HOME_SYSTEM_BUSY] = 0;
}

/* Calls ReleaseSceneResources_021dffd4; the declaration without the scene
 * argument is kept, so the argument register passes through unchanged. */
void CallReleaseSceneResources_021dffd4(void) {
    ReleaseSceneResources_021dffd4();
}
