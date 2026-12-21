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
