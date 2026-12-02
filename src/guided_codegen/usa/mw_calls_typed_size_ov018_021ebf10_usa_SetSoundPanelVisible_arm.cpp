typedef unsigned char u8;
extern "C" void target_0200ea20(void *, int);

extern "C" void ov018_021ebf10_usa_SetSoundPanelVisible(u8 *s, int value) {
  s[0x30544] = value;
  target_0200ea20(s + 0x174e4, s[0x30544]);
}
