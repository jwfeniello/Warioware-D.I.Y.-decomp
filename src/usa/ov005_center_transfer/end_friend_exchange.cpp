#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[];
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
int IsInStore(CenterScene *);
void ShowWindowText(CenterScene *, int text, MenuSprite *, BgLayer *),
    ShowPromptPlain(CenterScene *, MenuSprite *, SceneCallback onClose),
    CloseLink(CenterScene *, int),
    SetCenterStep(CenterScene *, int, SceneCallback);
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
