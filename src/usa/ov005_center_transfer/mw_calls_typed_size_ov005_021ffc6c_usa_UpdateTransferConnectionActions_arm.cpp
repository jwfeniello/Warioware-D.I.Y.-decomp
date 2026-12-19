/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WatchLinkErrors ov005_021ffc6c_usa_UpdateTransferConnectionActions
#define ShowLinkError target_021ffddc
#define gNoCallback target_020bfc00
#define gMpMgr target_021a2b34
#define IsChannelIdle target_0201dc28
#define HasTransferField0C target_0201daf4
#define IsScreenShown target_0220286c
#define IsWindowOpen target_02202b54
#define IsWindowClosed target_02202b90
#define GetTransferStateByte target_0201dc54
#define GetLinkErrorMessage target_021ff998
#define ShutDownMpSession target_0201db08
#define SetCenterStep target_021fc004
#define CancelPromptWindow target_020387d4
/* NAMES END */
#include "wwdiy/center_exchange.h"
struct Screen;
typedef void (Screen::*Action)();
extern "C" {
extern Action gNoCallback;
extern SceneCallback gCenterSteps[];
extern unsigned char *gMpMgr;
int IsChannelIdle(unsigned char *), HasTransferField0C(unsigned char *),
    IsScreenShown(CenterScene *),       /* the screen is shown, no fade */
    IsWindowOpen(CenterScene *),        /* the window is open */
    IsWindowClosed(CenterScene *),      /* the window is closed */
    GetTransferStateByte(unsigned char *), GetLinkErrorMessage(CenterScene *);
void ShutDownMpSession(unsigned char *), SetCenterStep(CenterScene *, int, Action),
    CancelPromptWindow(CenterScene *), ShowLinkError(CenterScene *);
}

/* Every frame: frees the wireless session once it is off and not wanted, and,
 * while the link is watched (WatchLink), shows its error - after closing the
 * window that is open - as soon as the session has recovered. */
extern "C" void WatchLinkErrors(CenterScene *scene) {
  int open, closed;
  unsigned char *session = gMpMgr;
  if (!scene->link->connected && IsChannelIdle(session)) {
    int freed = !HasTransferField0C(session);
    if (!freed)
      ShutDownMpSession(session);
  }
  if (scene->watchesLink && !scene->linkErrorShown && IsScreenShown(scene) &&
      !scene->nextPage.function) {
    open = IsWindowOpen(scene);
    closed = IsWindowClosed(scene);
    if (open == 0 && closed == 0)
      return;
    if (!GetTransferStateByte(session)) {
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
