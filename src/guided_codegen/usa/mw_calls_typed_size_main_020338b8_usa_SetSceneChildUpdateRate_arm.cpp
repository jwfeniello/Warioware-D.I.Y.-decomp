typedef unsigned char u8;
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
u8 *target_0201168c(u8 *, unsigned),
    *target_020b6384(u8 *, const void *, const void *, int);
}

extern "C" void main_020338b8_usa_SetSceneChildUpdateRate(u8 *scene, int rate) {
  int i = 0;
  int step = (rate << 12) / 120;
  for (; i < *(unsigned *)((*(u8 **)(scene + 0x10e0)) + 0xcc); i++) {
    u8 *object = target_0201168c((*(u8 **)(scene + 0x10e0)), i);
    if (object)
      object = target_020b6384(object, target_020c0544, target_020c0588, -1);
    *(int *)(object + 0x30) = step;
  }
}
