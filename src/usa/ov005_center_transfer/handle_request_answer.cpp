#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kResumeExchangeShelfStep gCenterSteps[494]  /* 021e7564 */
extern "C" void ShowPartnerWasFirst(CenterScene *), BeginReceiving(CenterScene *);

/* "Waiting for reply..." has closed: yes starts receiving, no gives "You
 * couldn't receive {11}." */
extern "C" void HandleRequestAnswer(CenterScene *scene) {
  if (scene->requestOpen)
    ShowPartnerWasFirst(scene);
  else {
    switch ((int)ReadPartnerCommand(scene->link, 1)) {
    case CENTER_LINK_YES:
      BeginReceiving(scene);
      break;
    case CENTER_LINK_NO: {
      SetMessageArg(&scene->textBuffer, 11, GetLoadedTitle(scene, scene->productKind));
      ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x8a)));
      ShowWindowText(scene, scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
      SceneCallback onOk = kResumeExchangeShelfStep;
      onOk.adjust -= SCENE_CALLBACK_ADJUST;
      ShowPromptSingleA(scene, onOk, gNoCallback);
      scene->root.flags &= ~SCENE_CONTROL_LOCKED;
      break;
    }
    }
  }
}
