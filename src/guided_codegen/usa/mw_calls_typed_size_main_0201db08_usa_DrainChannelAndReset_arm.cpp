typedef unsigned char u8;
extern "C" {
void target_0201dbf8(u8 *), target_0201e4dc(u8 *), target_02019f64(void *),
    target_0201a9c4(u8 *, u8 *), target_0201a9a0(u8 *, u8 *),
    target_0201d7d0(u8 *);
}

extern "C" void main_0201db08_usa_DrainChannelAndReset(u8 *s) {
  if (s[0x23bf] || *(int *)(s + 0x2378)) {
    target_0201dbf8(s);
    while ((s[0x23bf] == 0 && *(int *)(s + 0x2378) == 0 ? 1 : 0) == 0)
      target_0201e4dc(s);
  }
  target_02019f64(*(void **)(s + 0x1750));
  target_0201a9c4(s, s + 0x18);
  target_0201a9c4(s, s + 0x10);
  target_0201a9a0(s, s + 12);
  target_0201d7d0(s);
}
