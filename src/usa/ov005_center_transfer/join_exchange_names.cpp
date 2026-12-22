#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
int AreHandlesDone(CenterScene *, int commands, int send, int receive),
    IsPartnerGone(CenterScene *),             /* the partner has gone */
    HasMpError(unsigned char *session); /* MpMgr.error is set */
void WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    TerminatePartnerName(CenterScene *), ListenForCommand(CenterLink *);
}

/* The player who joined, waiting for the two names to cross. With `childAsks`
 * the question about the partner follows; otherwise this side accepts at once
 * and waits for the host's answer. */
extern "C" void JoinExchangeNames(CenterScene *scene) {
  if (AreHandlesDone(scene, 0, 1, 1)) {
    if (scene->timer < CENTER_WINDOW_FRAMES)
      return;
    TerminatePartnerName(scene);
    if (scene->childAsks) {
      StopSoundEffect(scene->soundA, 15);
      SceneCallback onClose = gCenterSteps[442] /* JoinAskPartner */;
      onClose.adjust -= SCENE_CALLBACK_ADJUST;
      scene->base.onClose = onClose;
      scene->requestStep = gNoCallback;
    } else {
      WatchLink(scene, 1, 1, gCenterSteps[446] /* CancelPartnerSearch */);
      scene->requestStep = gCenterSteps[449] /* JoinWaitForAnswer */;
      ListenForCommand(scene->link);
      SendLinkCommand(scene, CENTER_LINK_YES);
    }
  } else if (IsPartnerGone(scene) || HasMpError(gMpMgr)) {
    StopSoundEffect(scene->soundA, 15);
    SceneCallback onClose = gCenterSteps[452] /* ShowPartnerSearchFailed */;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
    scene->requestStep = gNoCallback;
  }
}
