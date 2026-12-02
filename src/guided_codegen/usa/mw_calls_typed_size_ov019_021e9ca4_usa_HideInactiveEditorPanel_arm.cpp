typedef unsigned char u8;
struct Widget {
  u8 pad[32];
  unsigned char b0 : 3, shown : 1, b1 : 3, disabled : 1;
  u8 rest[335];
};
extern "C" void target_0200ee2c(u8 *, int);

extern "C" void ov019_021e9ca4_usa_HideInactiveEditorPanel(u8 *s) {
  int active = 0;
  for (int i = 0; i < 15; i++) {
    Widget *w = &((Widget *)(s + 0xaad0))[i + 1];
    if (w->shown) {
      if (!w->disabled)
        active = 1;
    }
  }
  if (!active)
    target_0200ee2c(s + 0x37b8, 0);
}
