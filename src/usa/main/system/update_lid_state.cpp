#include "wwdiy/scene_manager.h"
#include "wwdiy/decls/main_data.h"
extern "C" {
int IsLidOrWorkerIdle(void *), PowerOnLcdsAfterLid(LidState *);
void TurnScreensOffForLid(LidState *), EnterLidSleep(LidState *), HandleOpenLid(LidState *);
}

/* Once a frame (RunSceneLoop). With the lid closed: the first frame either
 * only turns the screens off (powerOffOnClose or blankOnClose; the delay
 * becomes LID_SHOW_SCREENS) or arms a one-frame delay; with the LCDs
 * already off and sleep allowed again it powers them on and sleeps; when
 * the delay runs out it sleeps if sleep is allowed and the card is idle,
 * else it retries next frame. With the lid open HandleOpenLid runs. */
extern "C" void UpdateLidState(LidState *lid) {
  lid->opened = 0;
  if ((*(volatile unsigned short *)LID_KEYS_ADDRESS & (1 << LID_CLOSED_BIT)) >> LID_CLOSED_BIT) {
    if (!lid->screensOff) {
      if (lid->powerOffOnClose || lid->blankOnClose) {
        lid->sleepDelay = LID_SHOW_SCREENS;
        TurnScreensOffForLid(lid);
      } else
        lid->sleepDelay = 1;
    } else if (lid->lcdOff && !lid->powerOffOnClose && lid->canSuspend &&
               IsLidOrWorkerIdle(&gBackupDevice) && PowerOnLcdsAfterLid(lid))
      EnterLidSleep(lid);
    if (lid->sleepDelay > 0 && !--lid->sleepDelay) {
      if (lid->canSuspend && IsLidOrWorkerIdle(&gBackupDevice))
        EnterLidSleep(lid);
      else
        lid->sleepDelay = 1;
    }
  } else
    HandleOpenLid(lid);
}
