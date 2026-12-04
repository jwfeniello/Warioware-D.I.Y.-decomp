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
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void update(int, int, int);
  virtual void timeout();
  virtual void slot17();
  virtual void slot18();
  virtual void won();
  virtual void lost();
};
extern "C" {
int target_01ffd2b8(u8 *), target_020b3f68(int, int);
void target_01ffb374(u8 *, int), target_01ffc1a8(u8 *, int),
    target_01ffc2a0(u8 *), target_01ffdbdc(u8 *, int),
    target_01ffd420(u8 *, int, u8 *), target_020348c4(u8 *, int);
}

extern "C" void itcm_01ffb108_usa_AdvanceMicrogameSimulation(u8 *s,
                                                             int elapsed) {
  (*(int *)(s + 0x34)) += elapsed;
  int first = 1;
  while ((*(int *)(s + 0x34)) >= 4096) {
    s[0x26] = s[0x27];
    if (s[0x40] || s[0x41])
      (*(int *)(s + 0x30)) += elapsed;
    if (target_01ffd2b8(s)) {
      (*(int *)(s + 0x2c)) += elapsed;
      (*(int *)(s + 0x34)) -= 4096;
      continue;
    }
    target_01ffb374(s, first);
    (*(int *)(s + 0x48)) = target_020b3f68((*(int *)(s + 0x2c)) * 2, 15) / 4096;
    if (first) {
      first = 0;
      (*(int *)(s + 0x4c)) = (*(int *)(s + 0x48));
    }
    (*(int *)(s + 0x2c)) += 4096;
    if (target_01ffd2b8(s))
      (*(Display **)(s + 4))->timeout();
    else if (s[0x20])
      (*(Display **)(s + 4))
          ->update((*(int *)(s + 0x14)), (*(int *)(s + 0x3c)), s[0x44]);
    if (!s[0x26]) {
      target_01ffc1a8(s, 4096);
      target_01ffc2a0(s);
    }
    for (int i = 0; i < 15; ++i)
      target_01ffdbdc(s, i);
    (*(Display **)(s + 4))->tick(4096);
    if (target_01ffd2b8(s)) {
      target_01ffb374(s, 0);
      if (!s[0x40] && !s[0x41]) {
        s[0x41] = 1;
        s[0x43] = 1;
      }
      for (int i = 0; i < 15; ++i) {
        u8 *obj = s + i * 0x2a14;
        if (obj[0x50])
          switch (*(int *)(obj + 0x68)) {
          case 0:
          case 2:
          case 3:
          case 4:
          case 5:
            target_01ffd420(s, i, 0);
            break;
          }
      }
      for (int i = 0; i < 15; ++i)
        target_01ffdbdc(s, i);
    }
    (*(int *)(s + 0x34)) -= 4096;
    target_020348c4(s + 8, 4096);
    if (s[0x42])
      (*(Display **)(s + 4))->won();
    if (s[0x43])
      (*(Display **)(s + 4))->lost();
  }
}
