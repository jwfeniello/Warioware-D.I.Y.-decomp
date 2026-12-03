typedef unsigned char u8;
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern u8 target_021cad24[], target_021a2760[], target_021a0b20[];
unsigned short target_0203135c(u8 *);
unsigned target_02031868(int);
u8 *target_0200c3cc(u8 *, int);
void target_02011960(void *, int, int), target_02038ca0(u8 *, u8 *, u8 *),
    target_021fe378(u8 *), target_020168f8(u8 *),
    target_020169b0(u8 *, int, int, int, int, int, int),
    target_0200910c(u8 *, int, int, int, int, u8 *),
    target_0200ef78(u8 *, void *), target_0200ea20(u8 *, int),
    target_020176c4(u8 *, u8 *);
}
extern "C" u8 *target_021cb850;

extern "C" void ov017_021fd7f8_usa_OpenFrameSizePicker(u8 *s) {
  int i;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  for (i = 0; i < 4; i++) {
    unsigned have = target_0203135c(*owner);
    bool enough = (have >= target_02031868(i)) ? 1 : 0;
    if (!enough)
      target_02011960(&((Widget *)(s + 0x8018))[i], 1, 0);
  }
  target_02038ca0(s, s + 0x24d8, target_0200c3cc(target_021a2760, 0x100012));
  target_021fe378(s);
  if (!(*owner)[0x3101]) {
    target_020168f8(s + 0x1b224);
    target_020169b0(s + 0x1b224, 4, 4, 1, 1, 0, 0);
    target_0200910c(target_021a0b20, 3, 3, 26, 18, s + 0x2654);
  }
  target_02011960(s + 0x85d8, 0, s[0xfbc0]);
  target_0200ef78(s + 0x85d8, &((Widget *)(s + 0x8018))[s[0xfbc0]]);
  target_02011960(s + 0xf108, 0, s[0xfbc0]);
  target_0200ea20(s + 64472, 0);
  target_0200ea20(s + 9848, 0);
  target_0200ea20(s + 13744, 0);
  target_0200ea20(s + 26472, 0);
  target_0200ea20(s + 35368, 0);
  target_0200ea20(s + 32576, 1);
  target_0200ea20(s + 36688, 1);
  target_0200ea20(s + 39112, 1);
  target_0200ea20(s + 39696, 1);
  target_0200ea20(s + 40648, 1);
  target_0200ea20(s + 41600, 1);
  target_0200ea20(s + 43288, 0);
  target_0200ea20(s + 44976, 0);
  target_0200ea20(s + 50104, 0);
  target_0200ea20(s + 61488, 1);
  target_020176c4(s + 0x22e4, target_0200c3cc(target_021a2760, 0x110007));
}
