typedef unsigned char u8;
extern "C" void target_0200ea20(u8 *, int);

extern "C" void ov027_021e1310_usa_RefreshSignedLevelIndicator(u8 *s) {
  for (int i = 0; i < 25; i++)
    target_0200ea20(s + 0x27f8 + (i + 9) * 0x170, 0);
  target_0200ea20(s + 0x4628, 1);
  if (*(int *)(s + 0xd1d0) > 0) {
    for (int i = 0; i < *(int *)(s + 0xd1d0); i++)
      target_0200ea20(s + 0x27f8 + (i + 22) * 0x170, 1);
  } else if (*(int *)(s + 0xd1d0) < 0) {
    for (int i = 0; i > *(int *)(s + 0xd1d0); i--)
      target_0200ea20(s + 0x27f8 + (i + 20) * 0x170, 1);
  }
}
