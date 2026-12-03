typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[], *target_021cb850;
u8 *target_0200c3cc(u8 *, int), *target_02031018(u8 *, int, int);
int target_0203099c(u8 *, int, int);
void target_020376c4(u8 *, u8 *, int), target_0200ea20(u8 *, int),
    target_02011960(u8 *, int, int);
}
struct Widget {
  u8 pad[32];
  union {
    u8 flags;
    struct {
      u8 other : 7, disabled : 1;
    };
  };
  u8 rest[335];
  void disable(int value) { disabled = value; }
};
struct ObjectMenu {
  u8 pad[112112];
  Widget items[9];
  u8 gap[62744];
  int index, frame;
};

extern "C" void ov019_021fb548_usa_UpdateFrameSelectionControls(u8 *s) {
  if (!((ObjectMenu *)s)->index) {
    for (int i = 0; i < 5; ++i) {
      Widget *w = ((ObjectMenu *)s)->items + (i + 3);
      w->disable(1);
    }
    target_0200ea20(s + 0x1c2e0, 0);
    target_02011960(s + 0x10d60, 0, ((ObjectMenu *)s)->frame + 5);
  } else {
    for (int i = 0; i < 5; ++i) {
      Widget *w = ((ObjectMenu *)s)->items + (i + 3);
      w->disable(0);
    }
    target_0200ea20(s + 0x1c2e0, 1);
    target_02011960(s + 0x10d60, 0, ((ObjectMenu *)s)->frame);
  }
}
