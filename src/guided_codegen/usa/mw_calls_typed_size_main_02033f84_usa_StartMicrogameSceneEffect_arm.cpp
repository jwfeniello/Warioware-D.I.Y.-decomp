typedef unsigned char u8;
struct PaletteSlot {
  int flags;
  void *colors;
  int size;
};
extern "C" {
extern PaletteSlot target_021a0a6c[];
int target_02007eb0(int);
void target_02007a24(PaletteSlot *, int, u8 *),
    target_02007c60(PaletteSlot *, int, int, u8 *, int),
    target_02007a08(PaletteSlot *, int, void *, int, int);
}
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
void target_0200ea20(u8 *, int);
u8 *target_0201168c(u8 *, unsigned),
    *target_020b6384(u8 *, const void *, const void *, int);
}

extern "C" void
main_02033f84_usa_StartMicrogameSceneEffect(u8 *scene, int effect, int rate) {
  if (scene[0x10e4])
    return;
  switch (effect) {
  case 0:
    *(int *)(scene + 0x10d8) = 65536;
    break;
  case 1:
    *(int *)(scene + 0x10dc) = 30 << 12;
    break;
  case 2:
    if ((*(u8 **)(scene + 0x10e0))) {
      target_0200ea20((*(u8 **)(scene + 0x10e0)), 1);
      int i = 0;
      int step = (rate << 12) / 120;
      for (; i < *(unsigned *)((*(u8 **)(scene + 0x10e0)) + 0xcc); i++) {
        u8 *object = target_0201168c((*(u8 **)(scene + 0x10e0)), i);
        if (object)
          object =
              target_020b6384(object, target_020c0544, target_020c0588, -1);
        *(int *)(object + 0x30) = step;
        object[0x20] |= 16;
      }
    }
    break;
  case 3:
    scene[0x10e4] = 1;
    if ((*(u8 **)(scene + 0x10e0))) {
      for (unsigned i = 0; i < *(unsigned *)((*(u8 **)(scene + 0x10e0)) + 0xcc);
           i++) {
        u8 *object = target_0201168c((*(u8 **)(scene + 0x10e0)), i);
        if (object)
          object =
              target_020b6384(object, target_020c0544, target_020c0588, -1);
        object[0x20] &= ~16;
      }
    }
    target_02007a24(&target_021a0a6c[target_02007eb0(20)],
                    *(int *)(scene + 16) * 32, scene + 4236);
    target_02007a24(&target_021a0a6c[target_02007eb0(24)],
                    *(int *)(scene + 20) * 32, scene + 4236);
    break;
  }
}
