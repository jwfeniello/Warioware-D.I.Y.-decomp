#include "wwdiy/center_exchange.h"
struct Screen;
typedef void (Screen::*Action)();
extern "C" {
extern Action gNoCallback;
extern SceneCallback gCenterSteps[];
extern unsigned char *gMpMgr;
int IsMpSessionOff(unsigned char *), AreMpBuffersAllocated(unsigned char *),
    IsScreenShown(CenterScene *),       /* the screen is shown, no fade */
    IsWindowOpen(CenterScene *),        /* the window is open */
    IsWindowClosed(CenterScene *),      /* the window is closed */
    IsMpSessionBusy(unsigned char *), GetLinkErrorMessage(CenterScene *);
void ShutDownMpSession(unsigned char *), SetCenterStep(CenterScene *, int, Action),
    CancelPromptWindow(CenterScene *), ShowLinkError(CenterScene *);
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
