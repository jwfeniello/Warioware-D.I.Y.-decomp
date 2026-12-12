/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleOpenLid main_02026c6c_usa_HandleOpenLid
#define FsSyncCall_ba88 target_0209bb10
#define WakeSubScreenFromLidClose target_02026d78
#define ForwardLidCall_02006238 target_02006238
#define GX_DispOn target_0208fd80
#define gBackupDevice target_0219f920
#define IsLidOrWorkerIdle target_02007558
#define HandleLidStateChange target_02026b84
#define EnterLidSleep target_02026ae0
#define RetryCardOperation target_020076b4
#define PM_GoSleepMode target_0209bd10
#define OS_GetTick target_02094654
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
void HandleLidStateChange(Lid *), EnterLidSleep(Lid *), target_02026c6c(Lid *),
    RetryCardOperation(void *), ForwardLidCall_02006238(void *, int),
    PM_GoSleepMode(int, int, int);
unsigned long long OS_GetTick();
}
extern "C" {
void GX_DispOn(), FsSyncCall_ba88(int, int);
}

extern "C" void HandleOpenLid(Lid *s) {
  int ready = 1;
  if (s->state && s->delay == -1) {
    if (s->armed)
      ready = WakeSubScreenFromLidClose(s);
    else if (s->hold) {
      GX_DispOn();
      *(volatile unsigned *)0x04001000 |= 0x10000;
      if (s->mainScreen)
        FsSyncCall_ba88(0, 1);
      if (s->subScreen)
        FsSyncCall_ba88(1, 1);
    }
  }
  if (ready && !s->awake) {
    s->state = 0;
    s->changed = !s->awake;
    s->awake = 1;
    if (s->audio)
      ForwardLidCall_02006238(&target_020ca010, 0);
  }
}
