#include "wwdiy/scene_manager.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
void StopAllSequences(SoundSystem *, int), PM_GoSleepMode(int, int, int);
unsigned long long OS_GetTick();
}

/* Puts the system to sleep: lets the card work finish, mutes the sound
 * (when muteSound) and waits 10 ms for it, then PM_GoSleepMode until the
 * lid opens or the card is pulled. The wait is OS_TicksToMilliSeconds
 * written out (ticks * 64 / 33514). */
extern "C" void EnterLidSleep(LidState *lid) {
  RetryCardOperation(&gBackupDevice);
  unsigned long long start = OS_GetTick();
  if (lid->muteSound)
    StopAllSequences(&gSound, 1);
  while (((OS_GetTick() - start) * 64) / 33514 < LID_MUTE_WAIT_MS) {
  }
  PM_GoSleepMode(LID_WAKE_TRIGGERS, 0, 0);
  lid->awake = 0;
}
