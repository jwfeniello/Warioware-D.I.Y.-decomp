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

extern "C" void main_020269c0_usa_UpdateLidState(Lid *s) {
  s->changed = 0;
  if ((*(volatile unsigned short *)0x027fffa8 & 0x8000) >> 15) {
    if (!s->state) {
      if (s->blocked || s->hold) {
        s->delay = -1;
        target_02026b84(s);
      } else
        s->delay = 1;
    } else if (s->armed && !s->blocked && s->allowSleep &&
               target_02007558(&target_0219f920) && target_02026d78(s))
      target_02026ae0(s);
    if (s->delay > 0 && !--s->delay) {
      if (s->allowSleep && target_02007558(&target_0219f920))
        target_02026ae0(s);
      else
        s->delay = 1;
    }
  } else
    target_02026c6c(s);
}
