typedef unsigned char u8;
struct Flags {
  u8 low : 3, focus : 1, rest : 4;
};
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern u8 target_021cad24[];
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02037cf8(u8 *, u8 *, int, int), target_0200ea20(u8 *, int),
    target_02039d3c(u8 *);
int target_02030a34(u8 *, int, int);
}

extern "C" void ov019_021e4608_usa_ToggleEditorObjectVisibility(u8 *s,
                                                                u8 *button) {
  s[0x2b74c] = !s[0x2b74c];
  target_02037bd4(s, button, !s[0x2b74c], 1, 0);
  target_02037cf8(s, button, s[0x2b74c], 0);
  for (int i = 0; i < 15; ++i) {
    bool visible =
        s[0x2b74c] && target_02030a34(*(u8 **)(target_021cad24 + 0xb2c), i, 0);
    target_0200ea20(((u8 *)((Widget *)(s + 0x9468))[i].bytes), visible);
    target_0200ea20(
        ((Widget *)(s + 0x7ed8))[i].bytes,
        s[0x2b9c1] ||
            ((Flags *)(((u8 *)((Widget *)(s + 0x9468))[i].bytes) + 32))->focus);
  }
  target_02039d3c(s);
}
