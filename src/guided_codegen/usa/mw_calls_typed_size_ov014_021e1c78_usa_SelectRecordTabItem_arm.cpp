typedef unsigned char u8;
extern "C" {
extern u8 target_021a2b6e;
extern int target_021a2c28;
void target_02011960(u8 *, int, int), target_0200f144(u8 *, u8 *, int, int),
    target_021e1e3c(u8 *), target_021e1b2c(u8 *), target_021e1ad0(u8 *);
}

extern "C" void ov014_021e1c78_usa_SelectRecordTabItem(u8 *s, int selection) {
  *(int *)(s + 0x12968) = selection;
  if (!target_021a2b6e) {
    for (int i = 0; i < 4; i++)
      target_02011960((s + 0x3e04) + (i + 4) * 0x170, 0, 0);
    target_021a2c28 = selection;
    target_0200f144(s + 0x4984, (s + 0x3e04) + selection * 0x170, 8, 4);
    target_02011960((s + 0x3e04) + (selection + 4) * 0x170, 1, 0);
    if (*(int *)(s + 0x12964) == -1) {
      target_021e1e3c(s);
      target_021e1b2c(s);
      target_021e1ad0(s);
    }
  } else {
    for (int i = 0; i < 4; i++)
      target_02011960((s + 0x4f84) + (i + 4) * 0x170, 0, 0);
    s[0x5bc0] = selection;
    target_0200f144(s + 0x5b04, (s + 0x4f84) + selection * 0x170, 8, 4);
    target_02011960((s + 0x4f84) + (selection + 4) * 0x170, 1, 0);
    target_021e1e3c(s);
  }
}
