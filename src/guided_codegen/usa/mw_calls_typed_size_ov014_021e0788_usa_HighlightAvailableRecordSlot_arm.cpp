typedef unsigned char u8;
struct Attr {
  unsigned short low : 12, palette : 4;
};
extern "C" {
extern u8 target_021b5d24[];
extern int target_021a2c28;
int target_021e2330(u8 *, u8 *, int);
void target_021e1c78(u8 *, int), target_0200f144(u8 *, u8 *, int, int),
    target_0200ea20(u8 *, int);
}

extern "C" void ov014_021e0788_usa_HighlightAvailableRecordSlot(u8 *s) {
  int i;
  s[88] &= ~128;
  u8 *record = target_021b5d24;
  for (i = 0; i < 4; i++) {
    if (target_021e2330(s, record, i)) {
      u8 *widget = s + 0x3e04 + i * 0x170;
      ((Attr *)(widget + 0x164))->palette = 2;
      widget[32] |= 128;
    }
  }
  u8 *selected = s + 0x3e04 + *(int *)(s + 0x12964) * 0x170;
  ((Attr *)(selected + 0x164))->palette = 1;
  for (int i = 0; i < 4; i++) {
    if (!target_021e2330(s, record, i)) {
      target_021a2c28 = i;
      target_021e1c78(s, i);
      break;
    }
  }
  target_0200f144(s + 0x4984, s + 0x3e04 + target_021a2c28 * 0x170, 8, 4);
  s[0x264c] |= 128;
  target_0200ea20(s + 0x344c, 0);
  target_0200ea20(s + 0x3974, 1);
}
