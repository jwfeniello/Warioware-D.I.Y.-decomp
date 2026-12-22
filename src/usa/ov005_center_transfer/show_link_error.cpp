#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
void ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback),
    CloseLink(CenterScene *, int), StopDelivery(CenterScene *);
int GetLinkErrorMessage(CenterScene *);
}

/* Shows the error of the wireless link, closes it, and stops the delivery on
 * the top screen. OK runs onLinkLost. */
extern "C" void ShowLinkError(CenterScene *scene) {
  int message = GetLinkErrorMessage(scene);
  if (message < 0)
    message = CENTER_MESSAGE(0x7b);
  ShowWindowText(scene, GetMessageString(gMessageBank, message), &scene->control28610,
                  &scene->baseWindow2);
  SceneCallback onOk = gCenterSteps[15] /* FinishLinkError */;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
  CloseLink(scene, 1);
  StopSoundEffect(scene->soundA, 15);
  StopDelivery(scene);
  scene->linkErrorShown = 1;
}
