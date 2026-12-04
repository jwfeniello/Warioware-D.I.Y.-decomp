typedef unsigned char u8;
struct Display {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void tick(int);
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual int touched();
  virtual int touchX();
  virtual int touchY();
  virtual void slot15();
  virtual void slot16();
  virtual void emit(int, int);
};
extern "C" {
int target_020b3f68(int, int), target_01ffd2b8(u8 *), target_020313b4(u8 *),
    target_02031618(u8 *, int), target_01ff9700(u8 *, u8 *, int, int);
void target_01ffb108(u8 *, int);
}
struct PendingEvents {
  int count, id[8], x[8];
};

extern "C" void itcm_01ffae8c_usa_UpdateMicrogameInputAndSimulation(u8 *s) {
  if (s[0x25])
    return;
  int dt = target_020b3f68((*(int *)(s + 0x3c)) << 12, 120);
  if (s[0x40] || s[0x41])
    (*(int *)(s + 0x30)) += dt;
  if (target_01ffd2b8(s)) {
    (*(int *)(s + 0x2c)) += dt;
    (*(Display **)(s + 4))->tick(4096);
    return;
  }
  if ((*(Display **)(s + 4))->touched()) {
    for (int i = 0; i < target_020313b4(*(u8 **)s); ++i) {
      int object = target_02031618(*(u8 **)s, i);
      u8 *state = s + 0x50 + object * 0x2a14;
      if (!state[0])
        continue;
      int y = (*(Display **)(s + 4))->touchY();
      if (s[0x45])
        y = 128 - y;
      int x = (*(Display **)(s + 4))->touchX();
      if (s[0x44])
        x = 192 - x;
      if (target_01ff9700(state, *(u8 **)s, x, y)) {
        state[1] = 1;
        break;
      }
    }
    if ((*(Display **)(s + 4))->touchX() >= 0 &&
        (*(Display **)(s + 4))->touchX() < 192 &&
        (*(Display **)(s + 4))->touchY() >= 0 &&
        (*(Display **)(s + 4))->touchY() < 128)
      s[0x28] = 1;
  }
  target_01ffb108(s, dt);
  if ((*(int *)(s + 0x277c0)) < 8) {
    for (int i = 0; i < (*(int *)(s + 0x277c0)); ++i) {
      int x;
      if (s[0x44])
        x = 192 - (*(int *)(s + i * 4 + 0x277e4));
      else
        x = *(int *)(s + i * 4 + 0x277e4);
      int event = ((PendingEvents *)(s + 0x277c0))->id[i];
      (*(Display **)(s + 4))->emit(event, x);
    }
  } else {
    for (int j = 0; j < 8; ++j) {
      int i = (j + (*(int *)(s + 0x277c0))) % 8;
      int x;
      if (s[0x44])
        x = 192 - (*(int *)(s + i * 4 + 0x277e4));
      else
        x = *(int *)(s + i * 4 + 0x277e4);
      int event = ((PendingEvents *)(s + 0x277c0))->id[i];
      (*(Display **)(s + 4))->emit(event, x);
    }
  }
  (*(int *)(s + 0x277c0)) = 0;
}
