/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterLidSleep main_02026ae0_usa_EnterLidSleep
#define PM_GoSleepMode target_0209bd10
#define OS_GetTick target_02094654
#define gBackupDevice target_0219f920
#define RetryCardOperation target_020076b4
#define ForwardLidCall_02006238 target_02006238
/* NAMES END */
#include "wwdiy/scene_manager.h"
extern "C" {
extern char gBackupDevice;
void RetryCardOperation(void *), ForwardLidCall_02006238(SoundSystem *, int),
    PM_GoSleepMode(int, int, int);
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
    ForwardLidCall_02006238(&gSound, 1);
  while (((OS_GetTick() - start) * 64) / 33514 < LID_MUTE_WAIT_MS) {
  }
  PM_GoSleepMode(LID_WAKE_TRIGGERS, 0, 0);
  lid->awake = 0;
}
