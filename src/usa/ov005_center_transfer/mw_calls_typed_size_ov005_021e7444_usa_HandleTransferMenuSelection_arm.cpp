/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRequestAnswer ov005_021e7444_usa_HandleTransferMenuSelection
#define ShowPartnerWasFirst target_021e7218
#define BeginReceiving target_021e7ab0
#define ReadPartnerCommand target_021e5a34
#define SetMessageArg target_0200c250
#define GetLoadedTitle target_02202524
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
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
