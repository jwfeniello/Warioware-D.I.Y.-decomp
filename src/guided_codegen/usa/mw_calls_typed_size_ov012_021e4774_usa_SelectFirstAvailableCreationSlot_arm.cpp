typedef unsigned char u8;
struct Flags {
  u8 low : 3, focus : 1, middle : 3, disabled : 1;
};
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern int target_021a2c98;
void target_0200ea20(u8 *, int), target_0200ef78(u8 *, u8 *),
    target_0200ee2c(u8 *, int), target_021e45a8(u8 *), target_0200e360(u8 *);
}

extern "C" void ov012_021e4774_usa_SelectFirstAvailableCreationSlot(u8 *s) {
  target_0200ea20(s + 0x5e0c, 0);
  for (int i = 0; i < 15; ++i) {
    u8 *slot = ((Widget *)(s + 0x487c))[i].bytes;
    if (!((Flags *)(slot + 32))->disabled) {
      target_0200ea20(s + 0x5e0c, 1);
      s[0x5ec8] = i;
      target_0200ef78(s + 0x5e0c, slot);
      target_021a2c98 = i;
      target_0200ee2c(s + 0xcca4, 0);
      break;
    }
  }
  target_0200ea20(s + 0x60ec, ((Flags *)(s + 0x5e2c))->focus != 0);
  target_0200ee2c(s + 0xd05c, 0);
  target_021e45a8(s);
  target_0200e360(s + 0xc84);
}
