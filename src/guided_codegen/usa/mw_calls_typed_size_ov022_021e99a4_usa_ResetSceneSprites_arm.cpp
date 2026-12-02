
typedef unsigned char u8;
extern "C" {
extern int target_020c0b70, target_021a2c44;
void target_0200ea20(u8 *, int), target_021e41c4(u8 *);
}
extern "C" void ov022_021e99a4_usa_ResetSceneSprites(u8 *scene) {
  for (int i = 0; i < 3; i++)
    target_0200ea20(scene + 0x42d34 + i * 0x170, 1);
  for (int i = 0; i < 4; i++) {
    u8 *sprite = scene + 0x43184 + i * 0x170;
    *(int *)(sprite + 0xfc) = (target_020c0b70 << 12) / 120;
    target_0200ea20(sprite, 0);
  }
  for (int i = 0; i < target_021a2c44; i++)
    target_0200ea20(scene + 0x43184 + i * 0x170, 1);
  for (int i = 0; i < 4; i++)
    target_0200ea20(scene + 0x43744 + i * 0x170, 0);
  target_0200ea20(scene + 0x43d04, 0);
  target_0200ea20(scene + 0x43e74, 0);
  target_021e41c4(scene);
  if (scene[0x43fe4])
    scene[0x43fe4] = 0;
  else
    scene[0x43fe4] = 1;
}
