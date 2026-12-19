/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JoinHost ov005_021fded0_usa_UpdateTransferChannelMode
#define gMpMgr target_021a2b34
#define gNoCallback target_020bfc00
#define GetTransferChannelMode target_0201dc78
#define GetChannelCurrentState target_0201e16c
#define WatchLink target_021fff34
#define StopSoundEffect target_02005bb0
#define ExchangeNames target_021ff878
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern unsigned char *gMpMgr;
extern SceneCallback gCenterSteps[], gNoCallback;
int GetTransferChannelMode(unsigned char *session),   /* MpMgr.error */
    GetChannelCurrentState(unsigned char *session);   /* connected to the host */
void WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    StopSoundEffect(unsigned char *, int), ExchangeNames(CenterScene *);
}

/* Joining a host: once connected, exchanges the names. If the host has gone or
 * the connection failed (errors 2-4), the window closes after its second and
 * "Connection failed." follows; a fatal error is left to WatchLinkErrors. */
extern "C" void JoinHost(CenterScene *scene) {
  unsigned char *session = gMpMgr;
  int failed = 0;
  switch (GetTransferChannelMode(session)) {
  case 0:
    break;
  case 2:
  case 3:
  case 4:
    failed = 1;
    break;
  default:
    WatchLink(scene, 1, 1, gCenterSteps[424] /* CancelPartnerSearch */);
    return;
  }
  if (failed) {
    if (scene->timer >= CENTER_WINDOW_FRAMES) {
      StopSoundEffect(scene->soundA, 15);
      SceneCallback onClose = gCenterSteps[434] /* ShowPartnerSearchFailed */;
      onClose.adjust -= SCENE_CALLBACK_ADJUST;
      scene->base.onClose = onClose;
      scene->requestStep = gNoCallback;
    }
  } else if (GetChannelCurrentState(session)) {
    ExchangeNames(scene);
    scene->requestStep = gCenterSteps[439] /* JoinExchangeNames */;
  }
}
