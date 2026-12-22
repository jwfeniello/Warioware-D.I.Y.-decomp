#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov005_center_transfer.h"
/* SaveRecord.unknown2d7f: the theme number of the last challenge entered. */
#define SAVE_CHALLENGE_THEME (0x2D7F - SAVE_RECORD_2000)
#define SAVE_DIRTY OFFSET_OF(SaveManagerHigh, dirty)
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[], gCenterStepLeaveShelfOffline;
/* gSaveManager.record.challengesEntered (0x2CC8) */
extern unsigned FinishChallengeEntry_bss_021a59ec;
extern u8 gSaveManagerHigh[];
int StopStepAndLock(CenterScene *),
    ShowPendingWifiError(CenterScene *, SceneCallback offline, SceneCallback retry);
void FinishDeliveryProgress(CenterScene *),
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
