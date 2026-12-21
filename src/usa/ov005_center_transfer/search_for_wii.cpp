#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepStartWiiSearch;
#define kStartWiiSearch gCenterStepStartWiiSearch  /* 021e4c8c */
#define kCancelWiiSearch gCenterSteps2[52]  /* 021e5038 */

/* The Wii card: "Searching for Wii..." in a window with a cancel button, and
 * the step that looks for one. The worker: "First let's find a Wii to
 * connect with!" */
extern "C" void SearchForWii(CenterScene *scene) {
  StopWatchingLink(scene);
  StartLinkStep(scene, kStartWiiSearch);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x95)), &scene->control28610,
                         &scene->baseWindow1);
  SceneCallback cancel = kCancelWiiSearch;
  cancel.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleB(scene, cancel, gNoCallback);
  SetSignalShown(scene, 1, 0);
  PlaySoundEffect(scene->soundA, CENTER_SOUND_WAITING);
  ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x36)), 0);
}
