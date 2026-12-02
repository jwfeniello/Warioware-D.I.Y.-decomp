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

extern "C" void main_02026ae0_usa_EnterLidSleep(Lid *s) {
  target_020076b4(&target_0219f920);
  unsigned long long start = target_02094654();
  if (s->audio)
    target_02006238(&target_020ca010, 1);
  while (((target_02094654() - start) * 64) / 33514 < 10) {
  }
  target_0209bd10(12, 0, 0);
  s->awake = 0;
}
