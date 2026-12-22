#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
int GetMpError(unsigned char *session),   /* MpMgr.error */
    IsMpConnected(unsigned char *session);   /* connected to the host */
void WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    ExchangeNames(CenterScene *);
}

/* Joining a host: once connected, exchanges the names. If the host has gone or
 * the connection failed (errors 2-4), the window closes after its second and
 * "Connection failed." follows; a fatal error is left to WatchLinkErrors. */
extern "C" void JoinHost(CenterScene *scene) {
  unsigned char *session = gMpMgr;
  int failed = 0;
  switch (GetMpError(session)) {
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
  } else if (IsMpConnected(session)) {
    ExchangeNames(scene);
    scene->requestStep = gCenterSteps[439] /* JoinExchangeNames */;
  }
}
