/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmStocking ov005_021e7ea0_usa_ChooseTransferOptionPrompt
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define IsShelfEntryInExtraSlot target_02040060
#define HasShelfExtraItem target_02040038
#define AcceptStocking target_021e8054
#define ShowWindowText target_021fcb2c
#define ShowPromptChoice2 target_02038290
#define ShowHint target_021fc71c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kKeepStocking gCenterSteps[471]  /* 021e8100 */
#define kAcceptStocking_1 gCenterSteps[444]  /* 021e8054 */
#define kAcceptStocking_2 gCenterSteps[470]  /* 021e8054 */
extern "C" {
int IsShelfEntryInExtraSlot(Shelf *), HasShelfExtraItem(Shelf *);
void AcceptStocking(CenterScene *);
}

/* "OK" while a received product is stocked. If the product is still in the
 * hand (the extra slot of the shelf): "Return the product in the hand to
 * sender?", and the worker says "You...don't need it?!". If another one is
 * there because it was swapped out: "The product in the hand will be
 * deleted. Is that OK? Seriously?" */
extern "C" void ConfirmStocking(CenterScene *scene) {
  scene->accepted = 1;
  if (IsShelfEntryInExtraSlot(&scene->shelf)) {
    SceneCallback onYes, onNo;
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x8c)), &scene->control28610,
                           &scene->baseWindow2);
    onNo = kKeepStocking;             /* "Pick a place to stock it." again */
    onNo.adjust -= SCENE_CALLBACK_ADJUST;
    onYes = kAcceptStocking_1;
    onYes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, 0, onYes, onNo, gNoCallback, gNoCallback, gNoCallback);
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x18)), 0);
    scene->accepted = 0;
  } else if (HasShelfExtraItem(&scene->shelf)) {
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x87)), &scene->control28610,
                           &scene->baseWindow2);
    SceneCallback onYes = kAcceptStocking_2;
    onYes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, 0, onYes, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
  } else
    AcceptStocking(scene);
}
