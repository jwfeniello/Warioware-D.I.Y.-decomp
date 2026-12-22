#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps[];
void ShowPromptPlain(CenterScene *, MenuSprite *, SceneCallback onClose),
    CloseLink(CenterScene *, int);
}

/* After registering wirelessly: closes the link behind "Now disconnecting...
 * Please wait." and returns to the friend roster. */
extern "C" void EndFriendExchange(CenterScene *scene) {
  CloseLink(scene, 0);
  MenuSprite *box = (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x46)), box,
                  &scene->baseWindow1);
  SceneCallback onClose = gCenterSteps[57] /* ReturnToFriendList */;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  SceneCallback *closing = &onClose;
  ShowPromptPlain(scene, (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox),
                  *closing);
  SceneCallback step = gCenterSteps[113] /* CloseWhenLinkOff */;
  step.adjust -= SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->timer = 0;
}
