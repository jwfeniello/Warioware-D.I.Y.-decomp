typedef unsigned char u8;
struct Lid {
  int delay;
  u8 state;
  u8 awake : 1, changed : 1, allowSleep : 1, blocked : 1, armed : 1, hold : 1,
      audio : 1, extra : 1;
  u8 mainScreen, subScreen;
};
extern "C" {
extern char target_0219f920, target_020ca010;
int target_02007558(void *), target_02026d78(Lid *);
void target_02026b84(Lid *), target_02026ae0(Lid *), target_02026c6c(Lid *),
    target_020076b4(void *), target_02006238(void *, int),
    target_0209bd10(int, int, int);
unsigned long long target_02094654();
}
extern "C" {
void target_0208fd80(), target_0209bb10(int, int);
}

extern "C" void main_02026c6c_usa_HandleOpenLid(Lid *s) {
  int ready = 1;
  if (s->state && s->delay == -1) {
    if (s->armed)
      ready = target_02026d78(s);
    else if (s->hold) {
      target_0208fd80();
      *(volatile unsigned *)0x04001000 |= 0x10000;
      if (s->mainScreen)
        target_0209bb10(0, 1);
      if (s->subScreen)
        target_0209bb10(1, 1);
    }
  }
  if (ready && !s->awake) {
    s->state = 0;
    s->changed = !s->awake;
    s->awake = 1;
    if (s->audio)
      target_02006238(&target_020ca010, 0);
  }
}
