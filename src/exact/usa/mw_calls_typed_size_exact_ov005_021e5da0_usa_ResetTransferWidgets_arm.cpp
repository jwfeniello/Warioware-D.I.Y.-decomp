typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Scene {
  u8 before[0x10194];
  Widget widgets[2];
};
extern "C" void target_02201a5c(void *, void *, int, int);

extern "C" void ov005_021e5da0_usa_ResetTransferWidgets(Scene *s) {
  target_02201a5c(s, &s->widgets[0], 0, 1);
  Widget *w = s->widgets;
  target_02201a5c(s, &w[1], 0, 1);
}
