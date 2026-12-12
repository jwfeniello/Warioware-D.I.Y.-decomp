/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateLidState main_020269c0_usa_UpdateLidState
#define gBackupDevice target_0219f920
#define IsLidOrWorkerIdle target_02007558
#define EnterLidSleep target_02026ae0
#define WakeSubScreenFromLidClose target_02026d78
#define HandleLidStateChange target_02026b84
#define HandleOpenLid target_02026c6c
#define RetryCardOperation target_020076b4
#define ForwardLidCall_02006238 target_02006238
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
void HandleLidStateChange(Lid *), EnterLidSleep(Lid *), HandleOpenLid(Lid *),
    RetryCardOperation(void *), ForwardLidCall_02006238(void *, int),
    PM_GoSleepMode(int, int, int);
unsigned long long OS_GetTick();
}

extern "C" void UpdateLidState(Lid *s) {
  s->changed = 0;
  if ((*(volatile unsigned short *)0x027fffa8 & 0x8000) >> 15) {
    if (!s->state) {
      if (s->blocked || s->hold) {
        s->delay = -1;
        HandleLidStateChange(s);
      } else
        s->delay = 1;
    } else if (s->armed && !s->blocked && s->allowSleep &&
               IsLidOrWorkerIdle(&gBackupDevice) && WakeSubScreenFromLidClose(s))
      EnterLidSleep(s);
    if (s->delay > 0 && !--s->delay) {
      if (s->allowSleep && IsLidOrWorkerIdle(&gBackupDevice))
        EnterLidSleep(s);
      else
        s->delay = 1;
    }
  } else
    HandleOpenLid(s);
}
