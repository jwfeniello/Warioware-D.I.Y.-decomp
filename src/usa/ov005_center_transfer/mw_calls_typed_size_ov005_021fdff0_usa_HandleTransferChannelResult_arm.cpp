/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JoinExchangeNames ov005_021fdff0_usa_HandleTransferChannelResult
#define gNoCallback target_020bfc00
#define StopSoundEffect target_02005bb0
#define gMpMgr target_021a2b34
#define AreHandlesDone target_021fe940
#define IsPartnerGone target_021ff5a0
#define HasTransferChannelResult target_0201dc60
#define WatchLink target_021fff34
#define TerminatePartnerName target_0220137c
#define ListenForCommand target_021e9e20
#define SendLinkCommand target_021ff748
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern unsigned char *gMpMgr;
extern SceneCallback gCenterSteps[], gNoCallback;
int AreHandlesDone(CenterScene *, int commands, int send, int receive),
    IsPartnerGone(CenterScene *),             /* the partner has gone */
    HasTransferChannelResult(unsigned char *session); /* MpMgr.error is set */
void WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    StopSoundEffect(unsigned char *, int), TerminatePartnerName(CenterScene *),
    ListenForCommand(CenterLink *), SendLinkCommand(CenterScene *, int command);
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
  } else if (IsPartnerGone(scene) || HasTransferChannelResult(gMpMgr)) {
    StopSoundEffect(scene->soundA, 15);
    SceneCallback onClose = gCenterSteps[452] /* ShowPartnerSearchFailed */;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
    scene->requestStep = gNoCallback;
  }
}
