typedef unsigned char u8;
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
struct Attr {
  unsigned short low : 12, palette : 4;
};
extern "C" {
void target_0200ea20(u8 *, int), target_0200f144(u8 *, u8 *, int, int),
    target_0200e360(u8 *), target_02011960(u8 *, int, int),
    target_02037bd4(u8 *, u8 *, int, int, int);
unsigned short target_021e38b8(u8 *);
int target_021e3890(u8 *);
extern int target_021a2c90;
}

extern "C" void ov016_021e3684_usa_RefreshScenePaletteWidgets(u8 *s,
                                                              int selection) {
  *(int *)(s + 0xc6d0) = selection;
  if (selection >= 0 && selection < 8) {
    bool shown = ((Flags *)(s + 0x32a0))->shown != 0;
    target_0200ea20(s + 0x3280, 1);
    target_0200f144(s + 0x3280, s + 0x2700 + *(int *)(s + 0xc6d0) * 0x170, 8,
                    4);
    if (!shown)
      target_0200e360(s + 0x3280);
    unsigned short palette = target_021e38b8(s);
    int same = *(int *)(s + 0xc6c8) == *(int *)(s + 0xc6d0);
    for (int i = 0; i < 8; i++) {
      u8 *widget = s + 0x4400 + i * 0x170;
      target_02011960(widget, target_021a2c90, same);
      ((Attr *)(widget + 0x164))->palette = palette;
    }
    int label = target_021e3890(s);
    target_02037bd4(s, s + 0x61d8, target_021a2c90, label, 0);
    ((Attr *)(s + 0x633c))->palette = palette;
  } else
    target_0200ea20(s + 0x3280, 0);
}
