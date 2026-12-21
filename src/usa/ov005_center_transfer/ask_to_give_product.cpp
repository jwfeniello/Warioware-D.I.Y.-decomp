#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepDoNothing_3;
#define kRefuseRequest gCenterSteps[487]  /* 021e79d8 */
#define kGiveProduct gCenterSteps[412]  /* 021e7924 */
#define kDoNothing_021e552c gCenterStepDoNothing_3  /* 021e552c */
extern "C" void ReplaceBoxChoiceByShelf(CenterScene *);

/* The partner's wish is known: shows the shelf with that product, its case
 * on the top screen, and asks "Send {11}?"; the worker says "{0} wants this
 * product!" No button works meanwhile. */
extern "C" void AskToGiveProduct(CenterScene *scene) {
  ReplaceBoxChoiceByShelf(scene);
  scene->requestStep = gNoCallback;
  StartCenterFadeIn(scene, gNoCallback);
  const char *title = GetLoadedTitle(scene, scene->productKind);
  SetMessageArg(&scene->textBuffer, 11, title);
  const char *question = GetMessageString(gMessageBank, CENTER_MESSAGE(0x8f));
  ExpandTextMarkers(&scene->textBuffer, question);
  ShowWindowText(scene, scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
  SceneCallback onYes, onNo;
  onNo = kRefuseRequest;
  onNo.adjust -= SCENE_CALLBACK_ADJUST;
  onYes = kGiveProduct;
  onYes.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, 0, onYes, onNo, gNoCallback, gNoCallback, gNoCallback);
  RememberShelfSelection(scene);
  OpenShelf(scene, 0, 1, scene->productKind, scene->productSlot);
  SelectKindTab(scene, scene->productKind, 0, 1);
  SetFooterButton(scene, CENTER_BUTTON_BACK, 0, 1);
  SetFooterButton(scene, CENTER_BUTTON_SEND, 0, 1);
  SetFooterButton(scene, CENTER_BUTTON_REQUEST, 0, 1);
  scene->shelfActive = 0;
  SetMessageArg(&scene->textBuffer, 0, (const char *)scene->partnerName);
  const char *speech = GetMessageString(gMessageBank, CENTER_MESSAGE(0x00));
  ExpandTextMarkers(&scene->textBuffer, speech);
  ShowHint(scene, scene->textBuffer.text, 1);
  StartLinkStep(scene, kDoNothing_021e552c);
}
