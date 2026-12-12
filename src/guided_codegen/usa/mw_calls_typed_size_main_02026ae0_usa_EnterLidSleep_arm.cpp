/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterLidSleep main_02026ae0_usa_EnterLidSleep
#define OS_GetTick target_02094654
#define gBackupDevice target_0219f920
#define RetryCardOperation target_020076b4
#define ForwardLidCall_02006238 target_02006238
#define PM_GoSleepMode target_0209bd10
#define IsLidOrWorkerIdle target_02007558
#define WakeSubScreenFromLidClose target_02026d78
#define HandleLidStateChange target_02026b84
#define HandleOpenLid target_02026c6c
/* NAMES END */
typedef unsigned char u8;
struct Lid {
  int delay;
  u8 state;
  u8 awake : 1, changed : 1, allowSleep : 1, blocked : 1, armed : 1, hold : 1,
      audio : 1, extra : 1;
  u8 mainScreen, subScreen;
};
extern "C" {
extern char gBackupDevice, target_020ca010;
int IsLidOrWorkerIdle(void *), WakeSubScreenFromLidClose(Lid *);
void HandleLidStateChange(Lid *), target_02026ae0(Lid *), HandleOpenLid(Lid *),
    RetryCardOperation(void *), ForwardLidCall_02006238(void *, int),
    PM_GoSleepMode(int, int, int);
unsigned long long OS_GetTick();
}

extern "C" void EnterLidSleep(Lid *s) {
  RetryCardOperation(&gBackupDevice);
  unsigned long long start = OS_GetTick();
  if (s->audio)
    ForwardLidCall_02006238(&target_020ca010, 1);
  while (((OS_GetTick() - start) * 64) / 33514 < 10) {
  }
  PM_GoSleepMode(12, 0, 0);
  s->awake = 0;
}
