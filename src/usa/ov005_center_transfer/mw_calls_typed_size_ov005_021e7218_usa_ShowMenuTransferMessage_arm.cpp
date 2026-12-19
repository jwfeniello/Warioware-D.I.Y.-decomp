/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPartnerWasFirst ov005_021e7218_usa_ShowMenuTransferMessage
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kContinueAfterPartnerWasFirst gCenterSteps[337]  /* 021e731c */

/* The own command came too late. When the partner sends a product: "You
 * received a shipment from {0} just one step ahead!". When he wants one,
 * HandlePartnerCommand says so itself (tellRequestWasFirst). */
extern "C" void ShowPartnerWasFirst(CenterScene *scene) {
  scene->timer = 0;
  if (scene->partnerWasFirst) {
    SetMessageArg(&scene->textBuffer, 0, (const char *)scene->partnerName);
    if (scene->partnerCommand == CENTER_LINK_SEND) {
      ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x3a)));
      ShowWindowText(scene, scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
    } else {
      scene->tellRequestWasFirst = 1;
      scene->partnerWasFirst = 0;
      scene->requestOpen = 0;
      return;
    }
    SceneCallback onOk = kContinueAfterPartnerWasFirst;
    onOk.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onOk, gNoCallback);
  } else
    scene->requestOpen = 0;
}
