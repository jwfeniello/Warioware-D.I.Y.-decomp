#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kLeaveStockingShelf gCenterSteps[456]  /* 021e840c */

/* "Transmission complete!" or "You returned the product!" */
extern "C" void ShowStockingResult(CenterScene *scene) {
  ShowWindowText(
      scene, GetMessageString(gMessageBank, (scene->accepted != 0 ? CENTER_MESSAGE(0x4a) : CENTER_MESSAGE(0x49))),
      &scene->control28610, &scene->baseWindow1);
  SceneCallback onOk;
  onOk = kLeaveStockingShelf;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
}
