/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskShipToWii ov005_021e9930_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define GetLoadedTitle target_02202524
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowWindowText target_021fcb2c
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kShipToWiiStep gCenterSteps[409]  /* 021e9a20 */

/* "Send" on the shipping shelf: "Send {11}?" with the product's title.
 * Nothing without a product. */
extern "C" void AskShipToWii(CenterScene *scene) {
  const char *title = GetLoadedTitle(scene, scene->previewKind);
  if (title != 0) {
    SetMessageArg(&scene->textBuffer, 11, title);
    ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x8f)));
    ShowWindowText(scene, scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
    SceneCallback onYes;
    onYes = kShipToWiiStep;
    onYes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, &scene->control28610, onYes, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
    scene->timer = 0;
  }
}
