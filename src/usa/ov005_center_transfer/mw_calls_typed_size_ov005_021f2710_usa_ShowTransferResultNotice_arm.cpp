/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishChallengeEntry ov005_021f2710_usa_ShowTransferResultNotice
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define FinishChallengeEntry_bss_021a59ec target_021a59ec
#define gSaveRecord2000 target_021a4d24
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StopStepAndLock target_021fc6c4
#define ShowPendingWifiError target_02200620
#define FinishDeliveryProgress target_021e6ec4
#define WriteSaveAndWait target_0202c25c
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
#define GetChallengeThemeNumber target_021f08d0
/* NAMES END */
#include "wwdiy/center.h"
/* SaveRecord.unknown2d7f: the theme number of the last challenge entered. */
#define SAVE_CHALLENGE_THEME (0x2D7F - SAVE_RECORD_2000)
#define SAVE_DIRTY OFFSET_OF(SaveManagerHigh, dirty)
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[], gCenterStepLeaveShelfOffline;
/* gSaveManager.record.challengesEntered (0x2CC8) */
extern unsigned FinishChallengeEntry_bss_021a59ec;
extern u8 gSaveRecord2000[], gSaveManagerHigh[], gSaveManager[], gMessageBank[];
int GetMessageString(void *, int);
int StopStepAndLock(CenterScene *),
    ShowPendingWifiError(CenterScene *, SceneCallback offline, SceneCallback retry);
void FinishDeliveryProgress(CenterScene *), WriteSaveAndWait(u8 *),
    ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptSingleA(CenterScene *, SceneCallback, SceneCallback);
int GetChallengeThemeNumber(CenterScene *);
}

/* The entry is sent: "You shipped the product!" (0x07004b). Counts it for
 * the medals, remembers the theme and saves. */
extern "C" void FinishChallengeEntry(CenterScene *scene) {
    if (StopStepAndLock(scene) ||
        ShowPendingWifiError(scene, gCenterStepLeaveShelfOffline,
                            gCenterSteps[CENTER_STEP_CLOSE_SHELF_AFTER_ENTRY_ERROR]))
        return;
    FinishDeliveryProgress(scene);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x4B)),
                           &scene->control28610, &scene->baseWindow1);
    SceneCallback onClose = gCenterSteps[CENTER_STEP_CLOSE_SHELF_AFTER_ENTRY];
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onClose, gNoCallback);
    unsigned maximum = 9999;
    unsigned *const entered = &FinishChallengeEntry_bss_021a59ec;
    if (++*entered > maximum)
        *entered = maximum;
    gSaveRecord2000[SAVE_CHALLENGE_THEME] = GetChallengeThemeNumber(scene);
    gSaveManagerHigh[SAVE_DIRTY] = 1;
    WriteSaveAndWait(gSaveManager);
}
