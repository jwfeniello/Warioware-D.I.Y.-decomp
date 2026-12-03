typedef unsigned char u8;
struct Scene;
typedef void (Scene::*Action)();
extern "C" {
extern int target_020c0b78, target_021a2b80, target_021a2bd0, target_021a2b84,
    target_021a2bc8;
extern Action target_02206248, target_020bfc00;
extern u8 target_021a2cd4[], target_021a2b5f, target_021a2b65, *target_021a2b90,
    target_021a2d80[], target_021a2dc0[], target_021a2dcc[], target_021a3024[],
    target_021a4d24[];
void target_020956d8(u8 *, u8 *, unsigned), target_021e1134(u8 *),
    target_021fa5b0(u8 *, int), target_021fa784(u8 *, int),
    target_021fbcd8(u8 *, Action, int), target_021e3f78(u8 *, int),
    target_02202800(u8 *, Action);
}

extern "C" void ov005_021e0c84_usa_InitializeTransferSceneRecords(u8 *scene) {
  target_020c0b78 = 3;
  target_021a2cd4[30] = 0;
  target_021a2b80 = 0;
  target_021a2bd0 = 0;
  target_021a2b84 = 0;
  target_021a2bc8 = 0;
  target_021a2b5f = 0;
  target_021a2b65 = 0;
  target_020956d8(target_021a2d80, target_021a2b90 + 28, 64);
  target_020956d8(target_021a2dc0, target_021a2b90 + 104, 12);
  target_020956d8(target_021a2dcc, target_021a2b90 + 140, 600);
  target_020956d8(target_021a3024, target_021a2b90 + 740, 950);
  for (unsigned i = 0; i < 50; ++i)
    target_021a2b90[i * 19 + 0x2f6] = 0;
  target_021e1134(scene);
  *(int *)(scene + 0x28d14) = 3;
  target_021fa5b0(scene, 1);
  target_021fa784(scene, 2);
  *(int *)(scene + 0x25e4) = 1;
  target_021fbcd8(scene, target_02206248, 1);
  if (target_021a4d24[0xb1f] != 2)
    target_021e3f78(scene, 1);
  target_02202800(scene, target_020bfc00);
}
