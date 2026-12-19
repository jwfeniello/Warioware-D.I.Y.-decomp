/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForWiiStocking ov005_021e9d5c_usa_coord_pairs
#define gCenterStepReadWiiStocking target_022050f8
#define ShowPromptPlain target_020386ec_a296093163
#define StartLinkStep target_021fc26c_a3935904891
#define StopListeningForCommand target_021e9df4
#define ListenForCommand target_021e9e20
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReadWiiStocking;
extern void ShowPromptPlain(CenterScene *scene, void *control, SceneCallback onClose);
extern void StartLinkStep(CenterScene *scene, SceneCallback step);
#define kReadWiiStocking gCenterStepReadWiiStocking  /* 021e9e98 */
#define kShowWiiStockingResult gCenterSteps[399]  /* 021e9f28 */
void StopListeningForCommand(CenterLink *link);
void ListenForCommand(CenterLink *link);

/* "Place the product on the shelf on the Wii." Listens afresh for the
 * Wii's command. */
void WaitForWiiStocking(CenterScene *scene) {
    SceneCallback onClose;

    StartLinkStep(scene, kReadWiiStocking);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x98)), 0, &scene->baseWindow1);
    onClose = kShowWiiStockingResult;
    onClose.words[1] = onClose.words[1] - SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, 0, onClose);
    StopListeningForCommand(scene->link);
    ListenForCommand(scene->link);
}
