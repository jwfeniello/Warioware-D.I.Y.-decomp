#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepSendProductKind;
extern void ShowPromptPlain(CenterScene *scene, void *control, SceneCallback onClose);
extern void StartLinkStep(CenterScene *scene, SceneCallback step);
#define kReturnToShelfAfterGiving gCenterSteps[485]  /* 021e7a1c */
#define kSendProductKind gCenterStepSendProductKind  /* 021e6d28 */

/* "Send {11}?" answered yes: tells the partner and sends the product he
 * asked for, "Transmitting... Please wait." */
void GiveProduct(CenterScene *scene) {
    SceneCallback onClose;
    MenuSprite *carrier;

    scene->shelfActive = 1;
    SendLinkCommand(scene, CENTER_LINK_YES);
    carrier = ShowCarriers(scene, CENTER_CARRIER_DS_OUT);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x48)), carrier, &scene->baseWindow1);
    onClose = kReturnToShelfAfterGiving;
    onClose.words[1] = onClose.words[1] - SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, carrier, onClose);
    scene->answeringRequest = 1;
    StartLinkStep(scene, kSendProductKind);
}
