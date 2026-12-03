typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2bcc, target_021a2c8c;
int target_02031458(u8 *, int, int);
void target_02037cf8(u8 *, u8 *, int, int), target_02005ba4(u8 *, int),
    target_02037bd4(u8 *, u8 *, int, int, int), target_021f180c(u8 *),
    target_021f2d0c(u8 *), target_021f311c(u8 *), target_021f388c(u8 *, int),
    target_021f3ae8(u8 *, int), target_021f3518(u8 *),
    target_0200ea20(u8 *, int);
}

extern "C" void ov017_021eb18c_usa_ToggleEditorAnimationMode(u8 *scene,
                                                             u8 *button) {
  if (target_02031458(*(u8 **)(target_021cad24 + 0xb2c), target_021a2bcc,
                      target_021a2c8c) <= 1) {
    target_02037cf8(scene, button, 2, 0);
    target_02005ba4(scene + 0x2b64, 3);
    return;
  }
  scene[0x1cda8] = !scene[0x1cda8];
  target_02037bd4(scene, button, !scene[0x1cda8], 1, 0);
  target_02037cf8(scene, button, scene[0x1cda8], 0);
  *(int *)(scene + 0xef2c) = -32768;
  target_021f180c(scene);
  target_021f2d0c(scene);
  target_021f311c(scene);
  target_021f388c(scene, 0);
  target_021f3ae8(scene, 0);
  target_021f3518(scene);
  for (int i = 0; i < 4; i++)
    target_0200ea20(scene + 0x10a58 + i * 368, 0);
}
