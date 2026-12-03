typedef unsigned char u8;
extern "C" {
extern int target_021cc990[], target_021a2c90;
extern u8 target_021a2d24[];
int target_0202a4b4(u8 *, int, int);
void target_0202a4a0(u8 *, int, int, u8), target_0203a2dc(u8 *, int);
}
struct Flags {
  u8 pad[0x2c31];
  u8 value;
};

extern "C" void ov016_021e0810_usa_UpdateSceneRecordProgress(u8 *s) {
  int *state = target_021cc990;
  u8 *data = target_021a2d24;
  int stage = state[58];
  if (target_0202a4b4(data, state[56], state[57]) < stage + 2)
    target_0202a4a0(data, state[56], state[57], state[58] + 2);
  switch (state[56]) {
  case 0:
    if (state[57] < 2 && !target_0202a4b4(data, state[56], state[57] + 1))
      target_0202a4a0(data, state[56], state[57] + 1, 1);
    {
      Flags *flags = (Flags *)(data + (state[57] + 36));
      if (!flags->value)
        flags->value = 1;
    }
    break;
  case 1:
    if (!data[0x2c58])
      data[0x2c58] = 1;
    break;
  case 2:
    if (!data[0x2b24])
      data[0x2b24] = 1;
    if (!data[0x2c59])
      data[0x2c59] = 1;
    break;
  }
  switch (target_021a2c90) {
  case 0:
    target_0203a2dc(s + 0xc144, 6);
    break;
  case 1:
    target_0203a2dc(s + 0xc144, 13);
    break;
  case 2:
    target_0203a2dc(s + 0xc144, 20);
    break;
  }
}
