typedef unsigned char u8;
extern "C" {
int target_01ffb500(u8 *, int, int, int);
void target_01ffb8ac(u8 *, int, int), target_01ffc0bc(u8 *),
    target_01ffdbdc(u8 *, int), target_01ffde6c(u8 *, int, int);
}

extern "C" void itcm_01ffb374_usa_RunMicrogameObjectRules(u8 *runtime,
                                                          int tick) {
  // Sample all triggers before any object can change another object's switch.
  u8 triggered[15][6];
  for (int obj = 0; obj < 15; ++obj) {
    int rule;
    if ((runtime + obj * 0x2a14)[0x50]) {
      for (rule = 1; rule < 6; ++rule)
        triggered[obj][rule] = target_01ffb500(runtime, tick, obj, rule);
      *(short *)(runtime + obj * 0x2a14 + 0x2940) = 0;
    }
  }
  runtime[0x42] = 0;
  runtime[0x43] = 0;
  runtime[0x28] = 0;
  for (int i = 0; i < 15; ++i) {
    u8 *state = runtime + i * 0x2a14;
    state[0x54] = state[0x53];
    state[0x51] = 0;
    state[0x52] = 0;
  }
  if (!runtime[0x26]) {
    for (int obj = 0; obj < 15; ++obj) {
      if (!(runtime + obj * 0x2a14)[0x50])
        continue;
      for (int rule = 1; rule < 6; ++rule)
        if (triggered[obj][rule])
          target_01ffb8ac(runtime, obj, rule);
    }
  }
  target_01ffc0bc(runtime);  // Evaluate win conditions after actions run.
  for (int i = 0; i < 15; ++i)
    target_01ffdbdc(runtime, i);
  for (int i = 0; i < 15; ++i)
    *(short *)(runtime + i * 2 + 0x2777c) = 1 << i;
  for (int i = 0; i < 15; ++i)
    target_01ffde6c(runtime, i, i);
}
