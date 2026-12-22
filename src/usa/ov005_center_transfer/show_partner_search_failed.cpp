#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps2[], gNoCallback;
void ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback);
void ClearLinkError(CenterScene *);
}

/* Joining a host did not work: "Connection failed.", then back to the partner
 * search. */
extern "C" void ShowPartnerSearchFailed(CenterScene *scene) {
  ClearLinkError(scene);
  int text = GetMessageString(gMessageBank, CENTER_MESSAGE(0x45));
  ShowWindowText(scene, text, &scene->control28610, &scene->baseWindow2);
  SceneCallback onOk;
  onOk = CENTER_STEPS2(644) /* RestartPartnerSearch */;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
}
