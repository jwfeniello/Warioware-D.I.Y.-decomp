#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kSendOrRequest gCenterSteps2[6]  /* 021e648c */

/* The buttons "Send" and "Request" on the exchange shelf: "Send {11}?" or
 * "Request {11}?" with the product's title. Nothing without a product. */
extern "C" void AskSendOrRequest(CenterScene *scene) {
  const char *title = GetLoadedTitle(scene, scene->previewKind);
  if (title != 0) {
    SetMessageArg(&scene->textBuffer, 11, title);
    ExpandTextMarkers(&scene->textBuffer,
                      GetMessageString(gMessageBank, (scene->sending != 0 ? CENTER_MESSAGE(0x8f) : CENTER_MESSAGE(0x89))));
    ShowWindowText(scene, scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
    SceneCallback onYes;
    onYes = kSendOrRequest;
    onYes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, &scene->control28610, onYes, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
    scene->timer = 0;
  }
}
