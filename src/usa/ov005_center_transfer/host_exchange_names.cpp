#include "wwdiy/center_exchange.h"
extern "C" {
extern unsigned char *gMpMgr;
extern SceneCallback gCenterSteps[], gNoCallback;
int AreHandlesDone(CenterScene *, int commands, int send, int receive),
    IsPartnerGone(CenterScene *);             /* the partner has gone */
void StopSoundEffect(unsigned char *, int), TerminatePartnerName(CenterScene *),
    OpenMpEntry(unsigned char *session),   /* accepts children again, probably */
    StopLinkTransfers(CenterScene *);
}

/* Host, waiting for the two names to cross. When both are there (and the
 * window has been up for a second) the window closes and the question about
 * the partner follows. When the player who joined leaves again, waits for the
 * next one. */
extern "C" void HostExchangeNames(CenterScene *scene) {
  /* The Cancel button of the window is shown: it was not pressed. */
  int waiting = MENU_CONTROL_BITS(&scene->base.promptButtons[PROMPT_SINGLE_B])->visible ? 1 : 0;
  if (AreHandlesDone(scene, 0, 1, 1)) {
    if (waiting && scene->timer >= CENTER_WINDOW_FRAMES) {
      TerminatePartnerName(scene);
      StopSoundEffect(scene->soundA, 15);
      SceneCallback onClose = gCenterSteps[206] /* HostAskPartner */;
      onClose.adjust -= SCENE_CALLBACK_ADJUST;
      scene->base.onClose = onClose;
      scene->requestStep = gNoCallback;
    }
  } else if (waiting && IsPartnerGone(scene)) {
    OpenMpEntry(gMpMgr);
    StopLinkTransfers(scene);
    scene->requestStep = gCenterSteps[208] /* HostWaitForPartner */;
  }
}
