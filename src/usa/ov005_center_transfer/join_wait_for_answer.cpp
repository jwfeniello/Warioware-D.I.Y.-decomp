#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
void StopSoundEffect(unsigned char *, int);
int HasPartnerAccepted(CenterScene *, int, int, int);
}

/* The player who joined has accepted: waits for the host's yes, then closes
 * the window and starts the exchange. */
extern "C" void JoinWaitForAnswer(CenterScene *scene) {
  int accepted = HasPartnerAccepted(scene, 1, 1, 1);
  if (accepted == 0)
    return;
  StopSoundEffect(scene->soundA, 15);
  {
    SceneCallback onClose = gCenterSteps[462] /* JoinStartExchange */;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
  }
  scene->requestStep = gNoCallback;
}
