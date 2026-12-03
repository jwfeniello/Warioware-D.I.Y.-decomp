typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
struct Widget {
  u8 prefix[32];
  unsigned char low : 7, hidden : 1;
  u8 more[167], animation[168];
};
extern "C" {
extern Callback target_02205588, target_022055f8;
extern u8 target_021a2760[];
void target_021fff00(u8 *), target_02201bec(u8 *, int, int),
    target_021fc26c(u8 *, Callback), target_021fc71c(u8 *, const char *, int),
    target_02201b00(u8 *, Widget *, Callback), target_0200aa2c(u8 *, int);
const char *target_0200c3cc(u8 *, int);
}

extern "C" void ov005_021fd478_usa_ShowTransferChoiceWidgets(u8 *s) {
  target_021fff00(s);
  target_02201bec(s, 1, 0);
  target_021fc26c(s, target_02205588);
  target_021fc71c(s, target_0200c3cc(target_021a2760, *(int *)(s + 0x28e48)),
                  0);
  if (!s[0x25a1]) {
    s[0x25a1] = 1;
    target_02201bec(s, 1, 0);
    target_02201b00(s, ((Widget *)(s + 0x94ac)) + 3, target_022055f8);
  }
  Widget *widgets = (Widget *)(s + 0x94ac);
  for (int i = 0; i < 4; i++) {
    widgets[i].hidden = i != 3;
    if (i != 3)
      target_0200aa2c(widgets[i].animation, 107);
  }
}
