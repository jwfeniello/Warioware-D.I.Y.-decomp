/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskEndConnection ov005_021e5b30_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowWindowText target_021fcb2c
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kEndConnection gCenterSteps2[22]  /* 021e5c08 */

/* "Back" in the box choice: "End connection with {0}?" The name is set as
 * {11} here; {0} has it since the partner connected, probably. */
extern "C" void AskEndConnection(CenterScene *scene) {
  SetMessageArg(&scene->textBuffer, 11, (const char *)scene->partnerName);
  ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x4d)));
  ShowWindowText(scene, scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
  SceneCallback onYes;
  onYes = kEndConnection;
  onYes.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, &scene->control28610, onYes, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
}
