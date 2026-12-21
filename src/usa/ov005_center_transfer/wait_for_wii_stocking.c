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
