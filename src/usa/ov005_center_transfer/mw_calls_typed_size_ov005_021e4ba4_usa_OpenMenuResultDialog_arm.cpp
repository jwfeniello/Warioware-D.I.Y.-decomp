/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SearchForWii ov005_021e4ba4_usa_OpenMenuResultDialog
#define gCenterStepStartWiiSearch target_02206148
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define StopWatchingLink target_021fff00
#define StartLinkStep target_021fc26c
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleB target_02038600
#define gNoCallback target_020bfc00
#define SetSignalShown target_02201bec
#define PlaySoundEffect target_02005ba4
#define ShowHint target_021fc71c
/* NAMES END */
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
