/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskEndWiiConnection ov005_021e8650_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kEndWiiConnection gCenterSteps[480]  /* 021e86fc */

/* "Back" in the Wii menu: "End connection with Wii?" */
extern "C" void AskEndWiiConnection(CenterScene *scene) {
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x94)), &scene->control28610,
                         &scene->baseWindow1);
  SceneCallback onYes;
  onYes = kEndWiiConnection;
  onYes.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, &scene->control28610, onYes, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
}
