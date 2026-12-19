/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandlePartnerCommand ov005_021e69ec_usa_DispatchTransferResponse
#define ResetMpHandle target_020186dc
#define StartLinkStep target_021fc26c
#define gCenterStepReceiveRequestedKind target_02205f88
#define gCenterStepSendProductKind_2 target_02205f80
#define gCenterStepSendRequestedKind target_02205f78
#define gMpMgr target_021a2b34
#define GetTransferChannelChecked target_0201d91c
#define BeginReceiving target_021e7ab0
#define WithdrawSentCommand target_021e6cbc
#define SendLinkCommand target_021ff748
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowWindowText target_021fcb2c
#define ReadPartnerCommand target_021e5a34
#define ReceiveFromPartner target_021ff694
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
#define WatchLink target_021fff34
#define SendToPartner target_021ff5e0
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepReceiveRequestedKind;
extern "C" SceneCallback gCenterStepSendProductKind_2;
extern "C" SceneCallback gCenterStepSendRequestedKind;
#define kDoNothing_021e770c gCenterSteps[511]  /* 021e770c */
#define kStopExchange gCenterSteps[510]  /* 021e61b4 */
#define kReceiveRequestedKind gCenterStepReceiveRequestedKind  /* 021e7570 */
#define kSendProductKind gCenterStepSendProductKind_2  /* 021e6d28 */
#define kSendRequestedKind gCenterStepSendRequestedKind  /* 021e7354 */
extern "C" {
extern int gMpMgr;
void GetTransferChannelChecked(int manager), BeginReceiving(CenterScene *), ResetMpHandle(void *handle);
}

/* Takes the partner's command, if one is there:
 *   SEND     he gives a product: answers yes and receives it
 *   REQUEST  he wants one: answers yes (which only says that the question
 *            arrived), receives which, and shows "You received a request!",
 *            or "... from {0} just one step ahead!"
 *   YES      to the own command: sends the product, or which one is wanted
 * The host ignores SEND and REQUEST while its own command is open. Then
 * looks after the own command's sender. */
extern "C" void HandlePartnerCommand(CenterScene *scene) {
  GetTransferChannelChecked(gMpMgr);
  switch ((unsigned char)ReadPartnerCommand(scene->link, 1)) {
  case CENTER_LINK_NONE:
    break;
  case CENTER_LINK_SEND:
    if (scene->isHost && scene->requestOpen)
      break;
    scene->requestOpen = 0;
    WithdrawSentCommand(scene->link);
    SendLinkCommand(scene, CENTER_LINK_YES);
    BeginReceiving(scene);
    return;
  case CENTER_LINK_REQUEST: {
    if (scene->isHost && scene->requestOpen)
      break;
    scene->requestOpen = 0;
    WithdrawSentCommand(scene->link);
    SendLinkCommand(scene, CENTER_LINK_YES);
    ReceiveFromPartner(scene, 0, &scene->productSlot, 4);
    if (scene->tellRequestWasFirst) {
      scene->tellRequestWasFirst = 0;
      SetMessageArg(&scene->textBuffer, 0, (const char *)scene->partnerName);
      ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x39)));
      ShowWindowText(scene, scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
    } else
      ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x3b)), &scene->control28610,
                             &scene->baseWindow1);
    SceneCallback onOk = kDoNothing_021e770c;
    onOk.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleA(scene, onOk, gNoCallback);
    scene->root.flags |= SCENE_CONTROL_LOCKED;
    WatchLink(scene, 1, 1, kStopExchange);
    StartLinkStep(scene, kReceiveRequestedKind);
    return;
  }
  case CENTER_LINK_YES:
    scene->requestOpen = 0;
    if (scene->sending)
      StartLinkStep(scene, kSendProductKind);
    else {
      scene->productSlot = scene->shelf.selected;
      SendToPartner(scene, 0, &scene->productSlot, 4);
      StartLinkStep(scene, kSendRequestedKind);
    }
    break;
  }
  unsigned char *link = (unsigned char *)scene->link;
  switch (*(int *)(link + 0x9c)) { /* commandOut.send.base.state */
  case MP_HANDLE_IDLE:
    break;
  case MP_HANDLE_REGISTERED:
    break;
  case MP_HANDLE_ACTIVE:
    break;
  case MP_HANDLE_DONE:
    ResetMpHandle(link + 0x98);
    break;
  case MP_HANDLE_FAILED:
    scene->linkFailed = 1;
    ResetMpHandle(link + 0x98);
    break;
  }
}
