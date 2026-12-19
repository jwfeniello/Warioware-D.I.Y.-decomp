/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWifiErrorWhenClosed ov005_022005a0_usa_TryOpenTransferPrompt
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define IsWindowClosed target_02202b90
#define ShowPendingWifiError target_02200620
/* NAMES END */
#include "wwdiy/center_exchange.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern unsigned char gTouchInput[];
unsigned char *GetTouchPosition(unsigned char *);
int IsWindowClosed(CenterScene *), ShowPendingWifiError(CenterScene *, Callback, Callback);
}

/* Shows an error of Nintendo WFC, if there is one, while no window is open and
 * the screen is not touched. */
extern "C" int ShowWifiErrorWhenClosed(CenterScene *scene, Callback onDisconnected, Callback onFailed) {
  if (!IsWindowClosed(scene))
    return 0;
  if ((*(unsigned short *)(GetTouchPosition(gTouchInput) + 4) ? 1 : 0))
    return 0;
  return ShowPendingWifiError(scene, onDisconnected, onFailed);
}
