#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_wireless.h"
#include "wwdiy/decls/ov005_center_transfer.h"
struct Screen;
typedef void (Screen::*Action)();
extern "C" {
extern Action gNoCallback;
extern SceneCallback gCenterSteps[];
int IsScreenShown(CenterScene *), IsWindowOpen(CenterScene *),
    IsWindowClosed(CenterScene *), IsMpSessionBusy(unsigned char *),
    GetLinkErrorMessage(CenterScene *);
void ShowLinkError(CenterScene *);
}

/* Every frame: frees the wireless session once it is off and not wanted, and,
 * while the link is watched (WatchLink), shows its error - after closing the
 * window that is open - as soon as the session has recovered. */
extern "C" void WatchLinkErrors(CenterScene *scene) {
  int open, closed;
  unsigned char *session = gMpMgr;
  if (!scene->link->connected && IsMpSessionOff(session)) {
    int freed = !AreMpBuffersAllocated(session);
    if (!freed)
      ShutDownMpSession(session);
  }
  if (scene->watchesLink && !scene->linkErrorShown && IsScreenShown(scene) &&
      !scene->nextPage.function) {
    open = IsWindowOpen(scene);
    closed = IsWindowClosed(scene);
    if (open == 0 && closed == 0)
      return;
    if (!IsMpSessionBusy(session)) {
      int hasError = GetLinkErrorMessage(scene) >= 0;
      if (hasError) {
        SetCenterStep(scene, 0, gNoCallback);
        scene->root.flags &= ~SCENE_CONTROL_LOCKED;
        if (open) {
          SceneCallback onClose = gCenterSteps[34] /* ShowLinkError */;
          onClose.adjust -= SCENE_CALLBACK_ADJUST;
          scene->base.onClose = onClose;
          CancelPromptWindow(scene);
          scene->linkErrorShown = 1;
        } else if (closed)
          ShowLinkError(scene);
      }
    }
  }
}
