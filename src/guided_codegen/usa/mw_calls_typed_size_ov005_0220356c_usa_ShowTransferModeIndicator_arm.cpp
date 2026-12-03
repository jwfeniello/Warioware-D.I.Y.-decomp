typedef unsigned char u8;
struct Sprite {
  u8 bytes[368];
};
struct EnabledFlag {
  unsigned char enabled : 1, other : 7;
};
extern "C" {
void target_021fa784(u8 *, int), target_0200ea20(u8 *, int),
    target_021fa520(u8 *, int), target_0200aa2c(u8 *, short);
}

extern "C" void ov005_0220356c_usa_ShowTransferModeIndicator(u8 *s, int enabled,
                                                             int mode) {
  if (enabled) {
    target_021fa784(s, mode ? 23 : 24);
    target_0200ea20(s + 0x31ec, 1);
    ((EnabledFlag *)(s + 0x3218))->enabled = 1;
    target_021fa520(s, 0);
    target_0200ea20(((Sprite *)(s + 0x32c4))[2].bytes, 1);
    target_0200aa2c(((Sprite *)(s + 0x32c4))[2].bytes + 200, mode ? 207 : 208);
  } else {
    ((EnabledFlag *)(s + 0x3218))->enabled = 0;
  }
}
