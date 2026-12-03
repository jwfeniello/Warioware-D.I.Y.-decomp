typedef unsigned char u8;
struct Flags {
  u8 low : 3, visible : 1, other : 3, disabled : 1;
};
extern "C" {
extern u8 target_021a2760[], target_021e395c[], target_021a0ad0[],
    target_021e3a08[];
u8 *target_0200c3cc(u8 *, int);
void target_021e180c(u8 *, int), target_0200ea20(u8 *, int),
    target_0200ef78(u8 *, u8 *), target_02038ca0(u8 *, u8 *, u8 *),
    target_021e1f4c(u8 *), target_021e1c78(u8 *, int),
    target_02011960(u8 *, int, int), target_0200136c(u8 *),
    target_02009380(u8 *, u8 *, int, int), target_020176c4(u8 *, u8 *);
}

extern "C" void ov014_021e0ae8_usa_OpenRecordSlotPicker(u8 *s, int mode) {
  target_021e180c(s, mode);
  target_0200ea20(s + 0x4eac, 1);
  target_0200ea20(s + 0x630c, 0);
  target_0200ea20(s + 0x647c, 0);
  target_0200ea20(s + 0x5b04, 0);
  for (int i = 0; i < 4; i++) {
    u8 *widget = s + 0x4f84 + i * 0x170;
    if (!((Flags *)(widget + 32))->disabled) {
      target_0200ea20(s + 0x5b04, 1);
      s[0x5bc0] = i;
      target_0200ef78(s + 0x5b04, widget);
      *(int *)(s + 0x12968) = i;
      break;
    }
  }
  target_02038ca0(s, s + 0x24d8, target_0200c3cc(target_021a2760, 0x1a0008));
  if (((Flags *)(s + 0x5b24))->visible) {
    target_0200ea20(s + 0x5de4, 1);
    target_021e1f4c(s);
    target_021e1c78(s, *(int *)(s + 0x12968));
  } else {
    for (int i = 0; i < 4; i++)
      target_02011960(s + 0x4f84 + (i + 4) * 0x170, 0, 0);
    target_0200ea20(s + 0x5de4, 0);
  }
  target_0200136c(target_021e395c);
  target_02009380(target_021a0ad0, target_021e3a08, 0, 0);
  target_020176c4(s + 0x22e4, target_0200c3cc(target_021a2760, 0x1b0000));
}
