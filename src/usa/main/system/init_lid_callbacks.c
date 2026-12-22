#include "wwdiy/scene_manager.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern int InitLidState();
extern void OnBeforeLidSleep(void *);
extern void OnAfterLidSleep(void *);
extern int target_0209c3a8();
extern int target_0209c3d8();

/* Builds gLid at start-up: PM_Init (0x0209b6b0, probably
 * PM_Init), the lid defaults, and two PM sleep callbacks that set and
 * clear lid.screensOff, registered with 0x0209c3a8 and 0x0209c3d8
 * (probably PM_AppendPreSleepCallback and PM_AppendPostSleepCallback). */
int InitLidCallbacks(LidHolder *holder)
{
  PM_Init();
  InitLidState(holder);
  holder->beforeSleep.callback = OnBeforeLidSleep;
  holder->beforeSleep.arg = &holder->lid.screensOff;
  holder->afterSleep.callback = OnAfterLidSleep;
  holder->afterSleep.arg = &holder->lid.screensOff;
  target_0209c3a8(&holder->beforeSleep);
  return target_0209c3d8(&holder->afterSleep);
}
