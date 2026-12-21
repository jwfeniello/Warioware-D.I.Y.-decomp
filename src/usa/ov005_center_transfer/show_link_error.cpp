#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *),
    ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback),
    CloseLink(CenterScene *, int), StopSoundEffect(unsigned char *, int),
    StopDelivery(CenterScene *);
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
