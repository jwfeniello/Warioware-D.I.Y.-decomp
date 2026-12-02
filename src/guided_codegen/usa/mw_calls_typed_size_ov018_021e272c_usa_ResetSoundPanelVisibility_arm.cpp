typedef unsigned char u8;
extern "C" void target_0200ea20(void *, int);

extern "C" void ov018_021e272c_usa_ResetSoundPanelVisibility(u8 *s) {
  s[0x24c4] = 0;
  target_0200ea20(s + 0x32bc, !(s[0x24c4]));
}
