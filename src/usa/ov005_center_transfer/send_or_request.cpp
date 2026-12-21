#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kContinueAfterSendRefused gCenterSteps2[5]  /* 021e719c */
#define kHandleRequestAnswer gCenterSteps2[4]  /* 021e7444 */

/* Yes: tells the partner with one command (send or request) and shows
 * "Transmitting... Please wait." or "Waiting for reply..." until the answer
 * closes the window. */
extern "C" void SendOrRequest(CenterScene *scene) {
  scene->root.flags |= SCENE_CONTROL_LOCKED;
  if (scene->sending) {
    MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_DS_OUT);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x48)), carrier, &scene->baseWindow1);
    SceneCallback onClose = kContinueAfterSendRefused;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, carrier, onClose);
    scene->answeringRequest = 0;
  } else {
    MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_WAITING);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x8b)), carrier, &scene->baseWindow1);
    SceneCallback onClose = kHandleRequestAnswer;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, carrier, onClose);
    PlaySoundEffect(scene->soundA, CENTER_SOUND_WAITING);
  }
  SendLinkCommand(scene, scene->sending ? CENTER_LINK_SEND : CENTER_LINK_REQUEST);
  scene->requestOpen = 1;
  scene->partnerWasFirst = 0;
  scene->timer = 0;
}
