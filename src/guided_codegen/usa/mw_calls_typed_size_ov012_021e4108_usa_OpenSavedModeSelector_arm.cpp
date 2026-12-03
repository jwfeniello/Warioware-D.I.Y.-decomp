typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], target_021ef1d0[], target_021ef33c[],
    target_021a0ad0[];
void target_0200ea20(u8 *, int), target_0200e4a4(u8 *),
    target_0200ee2c(u8 *, int), target_0200ef78(u8 *, u8 *),
    target_0200136c(u8 *), target_02009380(u8 *, u8 *, int, int);
}
extern "C" {
extern u8 target_021a0a6c[], target_021a0a38[], target_021ef1c0[],
    target_021cb850[];
}

extern "C" void ov012_021e4108_usa_OpenSavedModeSelector(u8 *scene) {
  scene[88] &= ~128;
  target_0200ea20(scene + 10388, 0);
  target_0200ea20(scene + 39292, 0);
  target_0200ea20(scene + 97732, 0);
  target_0200ea20(scene + 99052, 1);
  target_0200ea20(scene + 12108, 0);
  target_0200ea20(scene + 14748, 0);
  target_0200ea20(scene + 15700, 0);
  scene[0x2f6c] |= 128;
  target_0200e4a4(scene + 0x18984);
  target_0200ee2c(scene + 0x18984, 1);
  target_0200e4a4(scene + 0x18af4);
  target_0200ee2c(scene + 0x18af4, 1);
  int mode = (*(u8 **)(target_021cad24 + 0xb2c))[0xe605];
  *(int *)(scene + 0x1e824) = mode;
  target_0200ef78(scene + 0x18814,
                  scene + 0x183c4 + *(int *)(scene + 0x1e824) * 368);
  target_0200136c(target_021ef1d0);
  target_02009380(target_021a0ad0, target_021ef33c, 0, 0);
}
