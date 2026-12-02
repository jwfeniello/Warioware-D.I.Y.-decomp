typedef unsigned char u8;
extern "C" {
void target_02037cf8(u8 *, u8 *, int, int), target_02011960(u8 *, int, int),
    target_0200ac00(u8 *), target_021fd5b0(u8 *, int, int, int),
    target_02005ba4(u8 *, int), target_02039d3c(u8 *);
}

extern "C" void ov019_021e8338_usa_SelectSecondEditorTab(u8 *s, u8 *w) {
  if (*(int *)(s + 0x2b744) == 1)
    return;
  if (w)
    target_02037cf8(s, w, 0, 0);
  *(int *)(s + 0x2b744) = 1;
  target_02011960(s + 0x5028, 0, *(int *)(s + 0x2b744) == 0);
  target_02011960(s + 0x5198, 0, *(int *)(s + 0x2b744) == 1);
  if (!w) {
    target_0200ac00(s + 0x50f0);
    target_0200ac00(s + 0x5260);
  }
  target_021fd5b0(s, 0, 0, 0);
  if (w)
    target_02005ba4(s + 0x29d8, 13);
  target_02039d3c(s);
}
