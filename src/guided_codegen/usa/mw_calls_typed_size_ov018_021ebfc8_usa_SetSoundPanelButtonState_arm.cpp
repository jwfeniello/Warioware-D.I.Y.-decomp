typedef unsigned char u8;
extern "C" void target_02011960(void *, int, int);

extern "C" void ov018_021ebfc8_usa_SetSoundPanelButtonState(u8 *s, int value) {
  s[0x2b778] = value;
  target_02011960(s + 0x32bc, s[0x2b778], 0);
}
